#include "Scene.hpp"
#include <utility>

Scene::Renderable& Scene::AddMesh(Mesh mesh)
{
	_renderable = {};
	_renderable.mesh = std::move(mesh);
	return _renderable;
}

Scene::Renderable& Scene::GetRenderable()
{
	return _renderable;
}

const Scene::Renderable& Scene::GetRenderable() const
{
	return _renderable;
}
