#include "Humanoid.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace
{
	constexpr float Pi = std::numbers::pi_v<float>;
	constexpr float RadiansPerTurn = 2.0f * Pi;
	constexpr float DegreesToRadians = Pi / 180.0f;
	constexpr float HeadingDegrees = -30.0f;
	constexpr float FloorY = -2.0f;

	constexpr float JumpDuration = 0.75f;
	constexpr float JumpHeight = 1.2f;
	constexpr float JumpArcScale = 4.0f; // Makes the parabola peak at JumpHeight.
	constexpr float JumpShoulderDegrees = 65.0f;
	constexpr float JumpElbowDegrees = 20.0f;
	constexpr float JumpHipDegrees = 30.0f;
	constexpr float JumpKneeDegrees = -55.0f;

	constexpr float WalkPeriod = 1.0f;
	constexpr float WalkShoulderSwingDegrees = -30.0f;
	constexpr float WalkElbowRestDegrees = 10.0f;
	constexpr float WalkElbowBendDegrees = 20.0f;
	constexpr float WalkHipSwingDegrees = 30.0f;
	constexpr float WalkKneeBendDegrees = -40.0f;

	const Vector3 TorsoColor{ 0.0f, 1.0f, 0.0f };
	const Vector3 LegColor{ 0.0f, 0.0f, 1.0f };
	const Vector3 SkinColor{ 1.0f, 225.0f / 255.0f, 190.0f / 255.0f };

	struct SidePose
	{
		float shoulder;
		float elbow;
		float hip;
		float knee;
		float legReach;
	};

	SidePose CalculateSidePose(const Humanoid::LimbDimensions& leg, bool walking, float swing, float tuck)
	{
		if (!walking)
		{
			return { JumpShoulderDegrees * tuck, JumpElbowDegrees * tuck,
				JumpHipDegrees * tuck, JumpKneeDegrees * tuck, leg.upper.y + leg.lower.y };
		}
		const float hip = WalkHipSwingDegrees * swing;
		const float knee = WalkKneeBendDegrees * std::max(0.0f, swing);
		const float shinAngle = (hip + knee) * DegreesToRadians;
		const float reach = leg.upper.y * std::cos(hip * DegreesToRadians)
			+ leg.lower.y * std::cos(shinAngle) + leg.lower.z * std::abs(std::sin(shinAngle)) / 2.0f;
		const float elbow = WalkElbowRestDegrees + WalkElbowBendDegrees * std::max(0.0f, -swing);
		return { WalkShoulderSwingDegrees * swing, elbow, hip, knee, reach };
	}
} // namespace

void Humanoid::SetMode(Mode mode)
{
	if (mode != Mode::Jump)
	{
		_walkOnGround = mode == Mode::Walk;
	}
	else if (!_jumpTime)
	{
		_jumpTime = 0.0f;
		_walkOnGround = false;
	}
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

	if (_walkOnGround)
	{
		_walkPhase = std::fmod(_walkPhase + deltaTime * RadiansPerTurn / WalkPeriod, RadiansPerTurn);
	}
}

void Humanoid::Draw(const Transform& transform, const std::function<void(const Matrix4&, const Vector3&)>& drawUnitCube) const
{
	const float jumpProgress = _jumpTime.value_or(0.0f) / JumpDuration;
	const float jumpHeight = JumpHeight * JumpArcScale * jumpProgress * (1.0f - jumpProgress);
	const float tuck = _jumpTime ? std::sin(Pi * jumpProgress) : 0.0f;
	const bool walking = _walkOnGround && !_jumpTime;
	const float swing = walking ? std::sin(_walkPhase) : 0.0f;

	const auto leftPose = CalculateSidePose(dimensions.legs.front(), walking, swing, tuck);
	const auto rightPose = CalculateSidePose(dimensions.legs.back(), walking, -swing, tuck);
	const float standingHeight = std::max({ 0.0f, leftPose.legReach, rightPose.legReach });

	auto position = transform.position;
	position.y += FloorY + standingHeight + jumpHeight;
	const Matrix4 root = Matrix4::rotationY(HeadingDegrees) * transform.rotation * Matrix4::translation(position);

	const auto drawSegment = [&](const Matrix4& parent, const Vector3& size, float centerY, const Vector3& color) {
		drawUnitCube(Matrix4::scale(size) * Matrix4::translation({ 0.0f, centerY, 0.0f }) * parent, color);
	};

	const auto drawLimb = [&](const Vector3& joint, const LimbDimensions& limb, float upperAngle, float lowerAngle, const Vector3& color) {
		const Matrix4 upperJoint = Matrix4::rotationX(upperAngle) * Matrix4::translation(joint) * root;
		drawSegment(upperJoint, limb.upper, -limb.upper.y / 2.0f, color);
		const Matrix4 lowerJoint = Matrix4::rotationX(lowerAngle) * Matrix4::translation({ 0.0f, -limb.upper.y, 0.0f }) * upperJoint;
		drawSegment(lowerJoint, limb.lower, -limb.lower.y / 2.0f, color);
	};

	drawSegment(root, dimensions.torso, dimensions.torso.y / 2.0f, TorsoColor);
	const Matrix4 headJoint = Matrix4::translation({ 0.0f, dimensions.torso.y, 0.0f }) * root;
	drawSegment(headJoint, dimensions.head, dimensions.head.y / 2.0f, SkinColor);

	const auto drawSide = [&](const LimbDimensions& arm, const LimbDimensions& leg, const SidePose& pose, float side) {
		const Vector3 shoulder{ side * (dimensions.torso.x + arm.upper.x) / 2.0f,
			dimensions.torso.y - arm.upper.x / 2.0f, 0.0f };
		drawLimb(shoulder, arm, pose.shoulder, pose.elbow, SkinColor);
		const float hipX = side * (dimensions.torso.x - leg.upper.x) / 2.0f;
		drawLimb({ hipX, 0.0f, 0.0f }, leg, pose.hip, pose.knee, LegColor);
	};
	drawSide(dimensions.arms.front(), dimensions.legs.front(), leftPose, -1.0f);
	drawSide(dimensions.arms.back(), dimensions.legs.back(), rightPose, 1.0f);
}
