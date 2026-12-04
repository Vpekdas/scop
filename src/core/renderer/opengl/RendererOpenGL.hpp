#pragma once

#include <SDL3/SDL.h>
#include <cstddef>
#include <cstdint>
#include <glad/glad.h>
#include <memory>

#include "core/Window.hpp"
#include "camera.hpp"
#include "core/renderer/IRenderer.hpp"

#include "IndexBuffer.hpp"
#include "ShaderOpenGL.hpp"
#include "TextureOpenGL.hpp"
#include "VertexBuffer.hpp"

// Ensure that if there is any GL error, it close the program and tell which GL
// error code happened. #x -> transform into a string. For development purpose.
#ifndef DEBUG

#define ASSERT(x)                                                                                                      \
    if (!(x))                                                                                                          \
        std::abort();
#define GlCall(x)                                                                                                      \
    GlClearError();                                                                                                    \
    x;                                                                                                                 \
    ASSERT(GlLogCall(#x, __FILE__, __LINE__))

#else
#define ASSERT(x) ((void)0)
#define GlCall(x) x
#endif

// Extract OpenGL errors contained in queue.
void GlClearError();
// Display OpenGl error code, function name and line.
bool GlLogCall(const char* function, const char* file, uint32_t line);

class RendererOpenGL : public IRenderer
{

    public:
    RendererOpenGL() = delete;
    explicit RendererOpenGL(Window& window);
    ~RendererOpenGL();

    void Start(const Scene::Renderable& renderable) override;
    void Update(const Camera& camera) override;
    void Render(const Scene::Renderable& renderable) override;

    void SetPolygonMode(RenderMode mode) override;

    void SwapBuffers() override;

    private:
    SDL_GLContext _GLContext;

    Window& _window;
    Matrix4 _viewMatrix;

    std::unique_ptr<VertexBuffer> _vb;

    std::unique_ptr<IndexBuffer> _ib;

    std::unique_ptr<ShaderOpenGL> _grayShader;
    std::unique_ptr<ShaderOpenGL> _textureShader;
    std::unique_ptr<ShaderOpenGL> _dissolveShader;

    std::unique_ptr<TextureOpenGL> _baseColorTexture;
    std::unique_ptr<TextureOpenGL> _dissolveNoiseTexture;

    uint32_t _VAO = 0;
};
