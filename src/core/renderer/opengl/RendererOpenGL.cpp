#include <cstddef>
#include "RendererOpenGL.hpp"
#include "IndexBuffer.hpp"
#include "core/Material.hpp"
#include "Mesh.hpp"
#include "ShaderOpenGL.hpp"
#include "TextureOpenGL.hpp"
#include <cstdio>
#include <print>

#include "camera.hpp"
#include "math/vector.hpp"

#include "SDL3/SDL_video.h"

#include <alloca.h>
#include <filesystem>
#include <string>
#include <vector>

void GlClearError()
{
    while (glGetError() != GL_NO_ERROR)
        ;
}

bool GlLogCall(const char* function, const char* file, unsigned int line)
{
    while (GLenum error = glGetError())
    {
        std::println(stderr, "[OpenGl Error] ({}): {} :{} {}", error, function, file, line);
        return false;
    }
    return true;
}

RendererOpenGL::RendererOpenGL(Window& window) : _window(window)
{
    _GLContext = SDL_GL_CreateContext(window.GetSDLWindow());

    if (!_GLContext)
    {
        throw std::runtime_error(SDL_GetError());
    }

    SDL_GL_MakeCurrent(_window.GetSDLWindow(), _GLContext);

    // Limiting frame rate (VSync).
    SDL_GL_SetSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        throw std::runtime_error(SDL_GetError());
    }

    std::println("Using Renderer: {} {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)),
                 reinterpret_cast<const char*>(glGetString(GL_VERSION)));
}

RendererOpenGL::~RendererOpenGL()
{
    SDL_GL_DestroyContext(_GLContext);
}

void RendererOpenGL::Start(const Scene::Renderable& renderable)
{
    const Mesh& mesh = renderable.mesh;
    const std::filesystem::path assets = ASSET_DIR;
    _baseColorTexture = std::make_unique<TextureOpenGL>(renderable.material.GetBaseColorTexturePath());

    GlCall(glEnable(GL_CULL_FACE));
    GlCall(glEnable(GL_DEPTH_TEST));
    GlCall(glDepthFunc(GL_LESS));
    GlCall(glEnable(GL_BLEND));
    GlCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

    GlCall(glGenVertexArrays(1, &_VAO));
    GlCall(glBindVertexArray(_VAO));

    _vb = std::make_unique<VertexBuffer>(mesh._vertexBuffer.data(), mesh._vertexBuffer.size() * sizeof(Vertex));
    _ib = std::make_unique<IndexBuffer>(mesh._verticesIndices.data(), mesh._verticesIndices.size());

    // Set up vertex attribute pointers. The first 3 float are the positions.
    // Vertex positions (attribute 0) on shader.
    GlCall(glEnableVertexAttribArray(0));
    GlCall(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, position))));

    // The next 2 float are the texture coordinates.
    // Texture coordinates (attribute 1) on shader.
    GlCall(glEnableVertexAttribArray(1));
    GlCall(glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, texCoord))));

    const auto projectionMatrix =
        Matrix4::perspective(45.0f, _window.GetWindowWidth(), _window.GetWindowHeight(), 0.1f, 1000.0f);

    const std::filesystem::path shaderDirectory = assets / "shaders/glsl";
    const auto vertexPath = (shaderDirectory / "Mesh.vert.glsl").string();
    _grayShader = std::make_unique<ShaderOpenGL>(vertexPath, (shaderDirectory / "Gray.glsl").string());
    _grayShader->Bind();
    _grayShader->SetUniformMat4f("u_ProjectionMatrix", projectionMatrix);

    _textureShader = std::make_unique<ShaderOpenGL>(vertexPath, (shaderDirectory / "Texture.glsl").string());
    _textureShader->Bind();
    _textureShader->SetUniform1i("u_Texture", 0);
    _textureShader->SetUniformMat4f("u_ProjectionMatrix", projectionMatrix);

    if (renderable.dissolveNoiseTexturePath)
    {
        _dissolveNoiseTexture = std::make_unique<TextureOpenGL>(*renderable.dissolveNoiseTexturePath);
        _dissolveShader = std::make_unique<ShaderOpenGL>(vertexPath, (shaderDirectory / "Dissolve.glsl").string());
        _dissolveShader->Bind();
        _dissolveShader->SetUniform1i("u_Texture", 0);
        _dissolveShader->SetUniform1i("u_DissolveTexture", 1);
        _dissolveShader->SetUniformMat4f("u_ProjectionMatrix", projectionMatrix);
    }
}

void RendererOpenGL::Update(const Camera& camera)
{
    _viewMatrix = Matrix4::rotationY(camera.rotationAngle) * Matrix4::translation(-camera.pos);
}

void RendererOpenGL::Render(const Scene::Renderable& renderable)
{
    GlCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

    const bool dissolving = _dissolveShader && renderable.dissolveAmount > 0.0f;
    const bool textured = renderable.textureBlend > 0.0f;
    auto& surfaceShader = textured ? *_textureShader : *_grayShader;
    ShaderOpenGL& shader = dissolving ? *_dissolveShader : surfaceShader;
    shader.Bind();

    if (textured || dissolving)
    {
        _baseColorTexture->Bind(0);
        shader.SetUniform1f("u_ModeFactor", renderable.textureBlend);
    }
    if (dissolving)
    {
        _dissolveNoiseTexture->Bind(1);
        shader.SetUniform1f("u_DissolveAmount", renderable.dissolveAmount);
    }
    shader.SetUniformMat4f("u_ViewMatrix", _viewMatrix);
    shader.SetUniformMat4f("u_ModelMatrix", renderable.transform.GetModelMatrix(renderable.mesh._pivot));

    GlCall(glBindVertexArray(_VAO));
    _ib->Bind();
    GlCall(glDrawElements(GL_TRIANGLES, _ib->getCount(), GL_UNSIGNED_INT, nullptr));
}

void RendererOpenGL::SwapBuffers()
{
    SDL_GL_SwapWindow(_window.GetSDLWindow());
}

void RendererOpenGL::SetPolygonMode(RenderMode mode)
{
    switch (mode)
    {
    case RenderMode::POINT:
        glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
        break;
    case RenderMode::LINE:
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        break;
    case RenderMode::FILL:
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        break;
    }
}
