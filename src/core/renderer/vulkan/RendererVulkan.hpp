#pragma once

#include <SDL3/SDL.h>
#include <array>
#include <cstddef>
#include <cstdint>
#include <glad/glad.h>
#include <optional>
#include <vector>
#include <vulkan/vulkan_raii.hpp>

#include "core/Window.hpp"
#include "camera.hpp"
#include "math/Matrix4.hpp"
#include "core/renderer/IRenderer.hpp"
#include "TextureVulkan.hpp"
#include "vulkan/vulkan.hpp"

constexpr int MAX_FRAMES_IN_FLIGHT = 2;

class RendererVulkan : public IRenderer
{

    public:
    RendererVulkan() = delete;
    explicit RendererVulkan(Window& window);
    ~RendererVulkan();

    void Start(const Scene::Renderable& renderable) override;
    void Update(const Camera& camera) override;
    void Render(const Scene::Renderable& renderable) override;
    void OnWindowResized() override
    {
        _framebufferResized = true;
    }

    void SetPolygonMode(RenderMode mode) override;

    void SwapBuffers() override;

    private:
    struct SampledImage
    {
        vk::raii::DeviceMemory memory;
        vk::raii::Image image;
        vk::raii::ImageView view;
    };

    struct PolygonPipelines
    {
        vk::raii::Pipeline gray{nullptr};
        vk::raii::Pipeline texture{nullptr};
        vk::raii::Pipeline dissolve{nullptr};
    };

    struct SurfaceParameters
    {
        float textureBlend;
        float dissolveAmount;
    };

    static vk::SurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR>& availableFormats);
    static vk::PresentModeKHR ChooseSwapPresentMode(const std::vector<vk::PresentModeKHR>& availablePresentModes);
    [[nodiscard]] vk::raii::ShaderModule CreateShaderModule(const std::vector<char>& code) const;
    vk::Extent2D ChooseSwapExtent(const vk::SurfaceCapabilitiesKHR& capabilities);
    static uint32_t ChooseSwapMinImageCount(const vk::SurfaceCapabilitiesKHR& surfaceCapabilities);
    void CreateInstance();
    void SetupDebugMessenger();
    std::optional<uint32_t> FindGraphicsPresentQueueFamily(const vk::raii::PhysicalDevice& device);
    bool IsDeviceSuitable(const vk::raii::PhysicalDevice& device);
    void PickPhysicalDevice();
    void CreateLogicalDevice();
    void CreateSurface();
    void CreateSwapChain();
    vk::raii::ImageView CreateImageView(const vk::Image& image, vk::Format format, vk::ImageAspectFlags aspectFlags);
    void CreateImageViews();
    void CreateDescriptorSetLayout();
    void CreateGraphicsPipelines();
    void CreateCommandPool();
    void CreateDepthResources();
    SampledImage UploadTexture(const TextureVulkan& texture, vk::Format format);
    void CreateTextureSampler();
    void CreateCommandBuffers();
    void CreateSyncObjects();
    void CreateVertexBuffer(const Mesh& mesh);
    void CreateWireframeIndexBuffer();
    void CreateUniformBuffers();
    void CreateDescriptorPool();
    void CreateDescriptorSets();
    std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> CreateBuffer(vk::DeviceSize size, vk::BufferUsageFlags usage,
                                                                     vk::MemoryPropertyFlags properties);
    std::pair<vk::raii::Image, vk::raii::DeviceMemory> CreateImage(uint32_t width, uint32_t height, vk::Format format,
                                                                   vk::ImageTiling tiling, vk::ImageUsageFlags usage,
                                                                   vk::MemoryPropertyFlags properties);

    void RecordCommandBuffer(uint32_t imageIndex, const SurfaceParameters& surface);
    void TransitionImageLayout(vk::Image image, vk::ImageLayout old_layout, vk::ImageLayout new_layout,
                               vk::AccessFlags2 src_access_mask, vk::AccessFlags2 dst_access_mask,
                               vk::PipelineStageFlags2 src_stage_mask, vk::PipelineStageFlags2 dst_stage_mask,
                               vk::ImageAspectFlags aspectFlags);
    void TransitionImageLayout(vk::raii::CommandBuffer& commandBuffer, const vk::raii::Image& image,
                               vk::ImageLayout oldLayout, vk::ImageLayout newLayout);
    void RecreateSwapChain();
    void CleanupSwapChain();

    uint32_t FindMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties);
    vk::Format FindSupportedFormat(const std::vector<vk::Format>& candidates, vk::ImageTiling tiling,
                                   vk::FormatFeatureFlags features);
    vk::Format FindDepthFormat();

    void CopyBuffer(vk::raii::Buffer& srcBuffer, vk::raii::Buffer& dstBuffer, vk::DeviceSize size);
    void CopyBufferToImage(vk::raii::CommandBuffer& commandBuffer, const vk::raii::Buffer& buffer,
                           vk::raii::Image& image, uint32_t width, uint32_t height);

    void UpdateUniformBuffer(uint32_t currentImage, const Scene::Renderable& renderable);

    vk::raii::CommandBuffer BeginSingleTimeCommands();
    void EndSingleTimeCommands(vk::raii::CommandBuffer&& commandBuffer);

#ifndef NDEBUG
    static vk::DebugUtilsMessengerCreateInfoEXT CreateDebugMessengerInfo();
    static VKAPI_ATTR vk::Bool32 VKAPI_CALL DebugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
                                                          vk::DebugUtilsMessageTypeFlagsEXT type,
                                                          const vk::DebugUtilsMessengerCallbackDataEXT* callbackData,
                                                          void* userData);
#endif
    vk::raii::Context _context;
    vk::raii::Instance _instance{nullptr};
#ifndef NDEBUG
    vk::raii::DebugUtilsMessengerEXT _debugMessenger{nullptr};
#endif
    vk::raii::SurfaceKHR _surface{nullptr};
    vk::raii::PhysicalDevice _physicalDevice{nullptr};
    vk::raii::Device _device{nullptr};
    vk::raii::Queue _queue{nullptr};
    uint32_t _queueFamilyIndex = 0;
    vk::raii::Queue _transferQueue{nullptr};
    uint32_t _transferQueueFamilyIndex = 0;
    vk::Extent2D _swapChainExtent{};
    vk::SurfaceFormatKHR _swapChainSurfaceFormat{};
    vk::raii::SwapchainKHR _swapChain{nullptr};
    std::vector<vk::Image> _swapChainImages{};
    std::vector<vk::raii::ImageView> _swapChainImageViews{};
    vk::raii::DescriptorSetLayout _descriptorSetLayout{nullptr};
    vk::raii::PipelineLayout _pipelineLayout{nullptr};
    std::array<PolygonPipelines, 3> _polygonPipelines;
    RenderMode _polygonMode = RenderMode::FILL;
    bool _supportsNonSolidFill = false;
    vk::raii::CommandPool _commandPool{nullptr};
    vk::raii::CommandPool _transferCommandPool{nullptr};
    std::vector<vk::raii::CommandBuffer> _commandBuffers{};
    std::vector<vk::raii::Semaphore> _presentCompleteSemaphores{};
    std::vector<vk::raii::Semaphore> _renderFinishedSemaphores{};
    std::vector<vk::raii::Fence> _inFlightFences{};
    uint32_t _frameIndex = 0;
    bool _framebufferResized = false;
    vk::raii::DeviceMemory _vertexBufferMemory{nullptr};
    vk::raii::Buffer _vertexBuffer{nullptr};
    vk::raii::DeviceMemory _wireframeIndexBufferMemory{nullptr};
    vk::raii::Buffer _wireframeIndexBuffer{nullptr};
    std::vector<vk::raii::Buffer> _uniformBuffers{};
    std::vector<vk::raii::DeviceMemory> _uniformBuffersMemory{};
    std::vector<void*> _uniformBuffersMapped{};
    vk::raii::DescriptorPool _descriptorPool{nullptr};
    std::vector<vk::raii::DescriptorSet> _descriptorSets{};
    std::optional<SampledImage> _baseColorImage;
    std::optional<SampledImage> _dissolveNoiseImage;
    vk::raii::Sampler _textureSampler{nullptr};
    vk::raii::DeviceMemory _depthImageMemory{nullptr};
    vk::raii::Image _depthImage{nullptr};
    vk::raii::ImageView _depthImageView{nullptr};

    Window& _window;
    Matrix4 _viewMatrix;

    uint32_t _vertexCount = 0;
    uint32_t _wireframeIndexCount = 0;
};
