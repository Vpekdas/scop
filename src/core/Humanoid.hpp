#pragma once

#include "Transform.hpp"
#include <array>
#include <functional>
#include <optional>

class Humanoid
{
public:
	enum class Mode
	{
		Idle,
		Walk,
		Jump
	};

	struct LimbDimensions
	{
		Vector3 upper;
		Vector3 lower;
	};

	struct Dimensions
	{
		Vector3 torso{ 1.15f, 1.4f, 0.62f };
		Vector3 head{ 0.68f, 0.72f, 0.66f };
		std::array<LimbDimensions, 2> arms = SymmetricLimbs({ { 0.34f, 0.74f, 0.38f }, { 0.30f, 0.68f, 0.33f } });
		std::array<LimbDimensions, 2> legs = SymmetricLimbs({ { 0.46f, 0.92f, 0.50f }, { 0.40f, 0.88f, 0.44f } });

	private:
		static std::array<LimbDimensions, 2> SymmetricLimbs(const LimbDimensions& limb) { return { limb, limb }; }
	};

	Dimensions dimensions;

	void SetMode(Mode mode);
	void Update(float deltaTime);
	void Draw(const Transform& transform, const std::function<void(const Matrix4&, const Vector3&)>& drawUnitCube) const;

private:
	bool _walkOnGround = false;
	std::optional<float> _jumpTime;
	float _walkPhase = 0.0f;
};
