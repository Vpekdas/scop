#include "Scene.hpp"
#include <stdexcept>

void Scene::LoadMesh(const std::string& path)
{
    _mesh = std::make_unique<Mesh>(path);
}

const Mesh& Scene::GetMesh() const
{
    if (!_mesh)
    {
        throw std::runtime_error("Scene: model not set");
    }

    return *_mesh;
}
