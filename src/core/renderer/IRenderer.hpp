#pragma once

#include "core/Scene.hpp"
#include "camera.hpp"

enum class RenderMode
{
    POINT,
    LINE,
    FILL
};

class IRenderer
{
    public:
    IRenderer() = default;
    virtual ~IRenderer() = default;

    virtual void Start(const Scene::Renderable& renderable) = 0;
    virtual void Update(const Camera& camera) = 0;
    virtual void Render(const Scene::Renderable& renderable) = 0;
    virtual void OnWindowResized() {}

    virtual void SetPolygonMode(RenderMode) = 0;

    virtual void SwapBuffers() = 0;
};
