#include "Scene.hpp"
#include <utility>

Scene::Renderable& Scene::AddMesh(Mesh mesh)
{
    _renderable = {std::move(mesh), Material{}, std::nullopt};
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
