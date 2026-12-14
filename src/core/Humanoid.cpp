#include "Humanoid.hpp"
#include "math/MatrixStack.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace
{
	constexpr float Pi = std::numbers::pi_v<float>;
	constexpr float JumpDuration = 0.75f;
	constexpr float JumpHeight = 1.15f;
	constexpr float WalkPeriod = 0.95f;
	constexpr float DegreesToRadians = Pi / 180.0f;
	constexpr float HeadingDegrees = -30.0f;
	constexpr float FloorY = -2.0f;

	struct LimbAngles
	{
		float shoulder = 0.0f;
		float elbow = 0.0f;
		float hip = 0.0f;
		float knee = 0.0f;
	};
} // namespace

void Humanoid::SetMode(Mode mode)
{
	if (mode == Mode::Jump)
	{
		if (!_jumpTime)
		{
			_jumpTime = 0.0f;
			_groundMode = Mode::Idle;
		}
		return;
	}

	_groundMode = mode;
}

void Humanoid::Update(float deltaTime)
{
	if (_jumpTime)
	{
		*_jumpTime += deltaTime;
		if (*_jumpTime < JumpDuration)
		{
			return;
		}
		deltaTime = *_jumpTime - JumpDuration;
		_jumpTime.reset();
	}

	if (_groundMode == Mode::Walk)
	{
		_walkPhase = std::fmod(_walkPhase + deltaTime * 2.0f * Pi / WalkPeriod, 2.0f * Pi);
	}
}

void Humanoid::Draw(const Transform& transform, const std::function<void(const Matrix4&)>& drawUnitCube) const
{
	std::array<LimbAngles, 2> angles{};
	float jumpHeight = 0.0f;
	float standingHeight = 0.0f;
	for (const auto& leg : dimensions.legs)
	{
		standingHeight = std::max(standingHeight, leg.upper.y + leg.lower.y);
	}

	if (_jumpTime)
	{
		const float progress = *_jumpTime / JumpDuration;
		jumpHeight = JumpHeight * 4.0f * progress * (1.0f - progress);
		const float tuck = std::sin(Pi * progress);
		angles.fill({ 65.0f * tuck, 22.0f * tuck, 30.0f * tuck, -55.0f * tuck });
	}
	else if (_groundMode == Mode::Walk)
	{
		standingHeight = 0.0f;
		float swing = std::sin(_walkPhase);
		for (size_t i = 0; i < angles.size(); ++i)
		{
			auto& pose = angles[i];
			pose = { -30.0f * swing, 8.0f + 18.0f * std::max(0.0f, -swing),
				29.0f * swing, -42.0f * std::max(0.0f, swing) };
			const auto& leg = dimensions.legs[i];
			const float shinAngle = (pose.hip + pose.knee) * DegreesToRadians;
			const float legReach = leg.upper.y * std::cos(pose.hip * DegreesToRadians) + leg.lower.y * std::cos(shinAngle) + leg.lower.z * std::abs(std::sin(shinAngle)) / 2.0f;
			standingHeight = std::max(standingHeight, legReach);
			swing = -swing;
		}
	}

	auto position = transform.position;
	position.y += FloorY + standingHeight + jumpHeight;
	MatrixStack stack(Matrix4::rotationY(HeadingDegrees) * transform.rotation * Matrix4::translation(position));

	auto drawSegment = [&](const Vector3& size, float centerY) {
		stack.PushLocal(Matrix4::scale(size) * Matrix4::translation({ 0.0f, centerY, 0.0f }));
		drawUnitCube(stack.Current());
		stack.Pop();
	};

	auto drawLimb = [&](const Vector3& joint, const LimbDimensions& limb,
						float upperAngle, float lowerAngle) {
		stack.PushLocal(Matrix4::rotationX(upperAngle) * Matrix4::translation(joint));
		drawSegment(limb.upper, -limb.upper.y / 2.0f);

		stack.PushLocal(Matrix4::rotationX(lowerAngle) * Matrix4::translation({ 0.0f, -limb.upper.y, 0.0f }));
		drawSegment(limb.lower, -limb.lower.y / 2.0f);
		stack.Pop();
		stack.Pop();
	};

	drawSegment(dimensions.torso, dimensions.torso.y / 2.0f);

	stack.PushLocal(Matrix4::translation({ 0.0f, dimensions.torso.y, 0.0f }));
	drawSegment(dimensions.head, dimensions.head.y / 2.0f);
	stack.Pop();

	float side = -1.0f;
	for (size_t i = 0; i < angles.size(); ++i)
	{
		const auto& pose = angles[i];
		const auto& arm = dimensions.arms[i];
		const auto& leg = dimensions.legs[i];
		const float shoulderX = side * (dimensions.torso.x + arm.upper.x) / 2.0f;
		const float shoulderY = dimensions.torso.y - arm.upper.x / 2.0f;
		drawLimb({ shoulderX, shoulderY, 0.0f }, arm, pose.shoulder, pose.elbow);

		const float hipX = side * (dimensions.torso.x - leg.upper.x) / 2.0f;
		drawLimb({ hipX, 0.0f, 0.0f }, leg, pose.hip, pose.knee);
		side = -side;
	}
}
