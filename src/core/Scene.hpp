#pragma once

#include "Mesh.hpp"
#include <memory>
#include <string>

class Scene
{
    public:
    void LoadMesh(const std::string& path);
    const Mesh& GetMesh() const;

    private:
    std::unique_ptr<Mesh> _mesh;
};
