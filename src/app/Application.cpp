#include "Application.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <chrono>
#include <memory>
#include <stdexcept>

#ifdef USE_OPENGL
#include "core/renderer/opengl/RendererOpenGL.hpp"
#endif

#ifdef USE_VULKAN
#include "core/renderer/vulkan/RendererVulkan.hpp"
#endif

Application::Application(uint32_t width, uint32_t height, const char* title) : _camera(0.0f, 0.0f, 10.0f)
{
    if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO))
    {
        throw std::runtime_error(SDL_GetError());
    }

    SDL_WindowFlags flags = 0;

#ifdef USE_OPENGL

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);

    flags = SDL_WINDOW_OPENGL;

#elif defined(USE_VULKAN)
    flags = SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE;

#endif

    _window = std::make_unique<Window>(width, height, title, flags);

#ifdef USE_OPENGL
    _renderer = std::make_unique<RendererOpenGL>(*_window);
#endif
#ifdef USE_VULKAN
    _renderer = std::make_unique<RendererVulkan>(*_window);
#endif
}

Application::~Application()
{
}

void Application::Run()
{
    if (!_renderer)
    {
        throw std::runtime_error("No renderer configured");
    }

    auto& renderable = _scene.GetRenderable();
    _renderer->Start(renderable);

    using Clock = std::chrono::steady_clock;
    auto lastTime = Clock::now();

    while (_isRunning)
    {
        const auto currentTime = Clock::now();
        const float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        ProcessInput(deltaTime, renderable);
        UpdateRenderable(deltaTime, renderable);
        _renderer->Update(_camera);
        _renderer->Render(renderable);
        _renderer->SwapBuffers();
    }
}

void Application::ProcessInput(float deltaTime, const Scene::Renderable& renderable)
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED || event.type == SDL_EVENT_QUIT)
        {
            _isRunning = false;
        }
        else if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED &&
                 event.window.windowID == SDL_GetWindowID(_window->GetSDLWindow()))
        {
            _renderer->OnWindowResized();
        }
        else if (event.type == SDL_EVENT_KEY_DOWN)
        {
            switch (event.key.key)
            {
            case SDLK_ESCAPE:
                _isRunning = false;
                break;
            case SDLK_F1:
                _renderer->SetPolygonMode(RenderMode::POINT);
                break;
            case SDLK_F2:
                _renderer->SetPolygonMode(RenderMode::LINE);
                break;
            case SDLK_F3:
                _renderer->SetPolygonMode(RenderMode::FILL);
                break;
            case SDLK_F4:
                _targetTextureBlend = renderable.textureBlend >= 1.0f ? 0.0f : 1.0f;
                break;
            case SDLK_F5:
                if (renderable.dissolveNoiseTexturePath)
                {
                    _dissolveActive = !_dissolveActive;
                }
                break;
            case SDLK_X:
                _rotationAxis = RotationAxis::X;
                break;
            case SDLK_Y:
                _rotationAxis = RotationAxis::Y;
                break;
            case SDLK_Z:
                _rotationAxis = RotationAxis::Z;
                break;
            case SDLK_SPACE:
                _rotationAxis = RotationAxis::NONE;
                break;
            }
        }
    }

    constexpr float movementSpeed = 10.0f;
    constexpr float turnSpeed = 10.0f;
    const bool* keys = SDL_GetKeyboardState(nullptr);
    const float moveX = (keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A]) * movementSpeed * deltaTime;
    const float moveZ = (keys[SDL_SCANCODE_S] - keys[SDL_SCANCODE_W]) * movementSpeed * deltaTime;
    const float turn = (keys[SDL_SCANCODE_LEFT] - keys[SDL_SCANCODE_RIGHT]) * turnSpeed * deltaTime;
    _camera.Move(Vector3(moveX, 0.0f, moveZ), turn);
}

void Application::UpdateRenderable(float deltaTime, Scene::Renderable& renderable)
{
    constexpr float rotationStep = 0.5f;
    auto& rotation = renderable.transform.rotation;
    switch (_rotationAxis)
    {
    case RotationAxis::X:
        rotation = rotation * Matrix4::rotationX(rotationStep);
        break;
    case RotationAxis::Y:
        rotation = rotation * Matrix4::rotationY(rotationStep);
        break;
    case RotationAxis::Z:
        rotation = rotation * Matrix4::rotationZ(rotationStep);
        break;
    case RotationAxis::NONE:
        break;
    }

    constexpr float blendStep = 0.02f;
    auto& textureBlend = renderable.textureBlend;
    textureBlend += std::clamp(_targetTextureBlend - textureBlend, -blendStep, blendStep);

    const float dissolveSpeed = _dissolveActive ? 0.75f : -0.75f;
    auto& dissolveAmount = renderable.dissolveAmount;
    dissolveAmount = std::clamp(dissolveAmount + deltaTime * dissolveSpeed, 0.0f, 1.0f);
}
