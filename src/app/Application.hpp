#pragma once

#include "core/Scene.hpp"
#include "core/Window.hpp"
#include "camera.hpp"
#include "core/renderer/IRenderer.hpp"
#include <memory>

class Application
{
    public:
    Application() = delete;
    explicit Application(uint32_t width, uint32_t height, const char* title);
    ~Application();

    void Run();

    Scene& GetScene()
    {
        return _scene;
    }

    private:
    enum class RotationAxis
    {
        NONE,
        X,
        Y,
        Z
    };

    void ProcessInput(float deltaTime, const Scene::Renderable& renderable);
    void UpdateRenderable(float deltaTime, Scene::Renderable& renderable);

    std::unique_ptr<Window> _window;
    Scene _scene;
    std::unique_ptr<IRenderer> _renderer;
    Camera _camera;

    RotationAxis _rotationAxis = RotationAxis::NONE;
    float _targetTextureBlend = 0.0f;
    bool _dissolveActive = false;
    bool _isRunning = true;
};
