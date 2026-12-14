#pragma once

#include "Humanoid.hpp"
#include "Material.hpp"
#include "Mesh.hpp"
#include "Transform.hpp"
#include <optional>
#include <string>

class Scene
{
public:
	struct Renderable
	{
		Mesh mesh;
		Material material;
		std::optional<std::string> dissolveNoiseTexturePath;
		Transform transform{};
		float textureBlend = 0.0f;
		float dissolveAmount = 0.0f;
		std::optional<Humanoid> humanoid;
	};

	Renderable& AddMesh(Mesh mesh);
	Renderable& GetRenderable();
	const Renderable& GetRenderable() const;

private:
	Renderable _renderable;
};
