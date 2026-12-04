#pragma once

#include <string>
#include <utility>

class Material
{
    public:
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
