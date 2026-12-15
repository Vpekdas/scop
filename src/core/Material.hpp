#pragma once

#include "math/vector.hpp"
#include <string>
#include <utility>

class Material
{
public:
	Vector3 baseColor{ 0.5f, 0.5f, 0.5f };

	Material() = default;
	explicit Material(std::string baseColorTexturePath)
		: _baseColorTexturePath(std::move(baseColorTexturePath))
	{
	}

	const std::string& GetBaseColorTexturePath() const
	{
		return _baseColorTexturePath;
	}

private:
	std::string _baseColorTexturePath;
};
