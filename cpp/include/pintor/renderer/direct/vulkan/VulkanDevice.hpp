/**
 * @file VulkanDevice.hpp
 * @brief Declares the stub direct-tier Vulkan device.
 */

#pragma once

#include <vector>

#include "pintor/renderer/direct/DirectDevice.hpp"
#include "pintor/renderer/direct/vulkan/VulkanCommandRecorder.hpp"

namespace pintor::renderer::direct::vulkan {

/**
 * @class VulkanDevice
 * @brief Stub direct-tier Vulkan render device.
 * @warning Resource creation and writes return ErrorCode::UnsupportedFeature;
 * commands and lifecycle operations are no-ops, mapping and native handles
 * return null, and the backbuffer handle is empty. Inherited method
 * documentation describes the intended interface contract, not working GPU
 * operations.
 */
class VulkanDevice final : public IDirectDevice {
public:
    /**
     * @brief Constructs the stub Vulkan device.
     * @param createInfo Device settings; currently unused.
     */
    explicit VulkanDevice(const DeviceCreateInfo& createInfo);
    /// @brief Destroys the stub device.
    ~VulkanDevice() override;

    // --- IRenderDevice ----------------------------------------------------
    /** @copydoc pintor::renderer::IRenderDevice::GetBackendKind */
    BackendKind GetBackendKind() const noexcept override;
    /** @copydoc pintor::renderer::IRenderDevice::GetDeviceInfo */
    const DeviceInfo& GetDeviceInfo() const noexcept override;
    /** @copydoc pintor::renderer::IRenderDevice::GetCapabilities */
    const DeviceCapabilities& GetCapabilities() const noexcept override;

    /** @copydoc pintor::renderer::IRenderDevice::CreateBuffer
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<BufferHandle> CreateBuffer(const BufferDesc& desc, BufferInitialData initialData) override;
    /** @copydoc pintor::renderer::IRenderDevice::CreateTexture
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<TextureHandle> CreateTexture(const TextureDesc& desc) override;
    /** @copydoc pintor::renderer::IRenderDevice::CreateSampler
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<SamplerHandle> CreateSampler(const SamplerDesc& desc) override;
    /** @copydoc pintor::renderer::IRenderDevice::CreateShaderModule
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<ShaderModuleHandle> CreateShaderModule(const ShaderModuleDesc& desc) override;
    /** @copydoc pintor::renderer::IRenderDevice::CreateGraphicsPipeline
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<PipelineHandle> CreateGraphicsPipeline(const GraphicsPipelineDesc& desc) override;
    /** @copydoc pintor::renderer::IRenderDevice::CreateComputePipeline
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<PipelineHandle> CreateComputePipeline(const ComputePipelineDesc& desc) override;
    /** @copydoc pintor::renderer::IRenderDevice::CreateRenderPass
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<RenderPassHandle> CreateRenderPass(const RenderPassDesc& desc) override;
    /** @copydoc pintor::renderer::IRenderDevice::CreateFramebuffer
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    Result<FramebufferHandle> CreateFramebuffer(const FramebufferDesc& desc) override;

    /** @copydoc pintor::renderer::IRenderDevice::DestroyBuffer
     * @note The current stub performs no operation.
     */
    void DestroyBuffer(BufferHandle handle) override;
    /** @copydoc pintor::renderer::IRenderDevice::DestroyTexture
     * @note The current stub performs no operation.
     */
    void DestroyTexture(TextureHandle handle) override;
    /** @copydoc pintor::renderer::IRenderDevice::DestroySampler
     * @note The current stub performs no operation.
     */
    void DestroySampler(SamplerHandle handle) override;
    /** @copydoc pintor::renderer::IRenderDevice::DestroyShaderModule
     * @note The current stub performs no operation.
     */
    void DestroyShaderModule(ShaderModuleHandle handle) override;
    /** @copydoc pintor::renderer::IRenderDevice::DestroyPipeline
     * @note The current stub performs no operation.
     */
    void DestroyPipeline(PipelineHandle handle) override;
    /** @copydoc pintor::renderer::IRenderDevice::DestroyRenderPass
     * @note The current stub performs no operation.
     */
    void DestroyRenderPass(RenderPassHandle handle) override;
    /** @copydoc pintor::renderer::IRenderDevice::DestroyFramebuffer
     * @note The current stub performs no operation.
     */
    void DestroyFramebuffer(FramebufferHandle handle) override;

    /** @copydoc pintor::renderer::IRenderDevice::MapBuffer
     * @note The current stub always returns null.
     */
    void* MapBuffer(BufferHandle handle, std::uint64_t offset, std::uint64_t size) override;
    /** @copydoc pintor::renderer::IRenderDevice::UnmapBuffer
     * @note The current stub performs no operation.
     */
    void UnmapBuffer(BufferHandle handle) override;
    /** @copydoc pintor::renderer::IRenderDevice::WriteBuffer
     * @note The current stub returns ErrorCode::UnsupportedFeature.
     */
    VoidResult WriteBuffer(BufferHandle handle, std::uint64_t offset,
                            Span<const std::byte> data) override;

    /** @copydoc pintor::renderer::IRenderDevice::BeginFrame
     * @note The current stub performs no operation.
     */
    void BeginFrame() override;
    /** @copydoc pintor::renderer::IRenderDevice::EndFrame
     * @note The current stub performs no operation.
     */
    void EndFrame() override;
    /** @copydoc pintor::renderer::IRenderDevice::WaitIdle
     * @note The current stub performs no operation.
     */
    void WaitIdle() override;

    /** @copydoc pintor::renderer::IRenderDevice::AcquireCommandRecorder */
    ICommandRecorder& AcquireCommandRecorder() override;
    /** @copydoc pintor::renderer::IRenderDevice::Submit
     * @note The current stub performs no operation.
     */
    void Submit(ICommandRecorder& recorder) override;

    /** @copydoc pintor::renderer::IRenderDevice::GetNativeHandle
     * @note The current stub always returns null.
     */
    void* GetNativeHandle() const noexcept override;

    // --- IDirectDevice ------------------------------------------------------
    /** @copydoc pintor::renderer::direct::IDirectDevice::NotifySurfaceResized
     * @note The current stub performs no operation.
     */
    void NotifySurfaceResized(Extent2D newSize) override;
    /** @copydoc pintor::renderer::direct::IDirectDevice::GetCurrentBackbuffer
     * @note The current stub returns an empty texture handle.
     */
    TextureHandle GetCurrentBackbuffer() const noexcept override;

private:
    /// @brief Identity and version information for the stub device.
    DeviceInfo m_deviceInfo;
    /// @brief Capability values reported by the stub device.
    DeviceCapabilities m_capabilities;
    /// @brief Recorder returned for command recording.
    VulkanCommandRecorder m_recorder;
};

/**
 * @brief Creates a stub Vulkan device.
 * @param createInfo Device creation settings.
 * @return A result containing an owning device pointer.
 * @warning Successful creation does not indicate that Vulkan is initialized.
 */
Result<RenderDevicePtr> CreateVulkanDevice(const DeviceCreateInfo& createInfo);

} // namespace pintor::renderer::direct::vulkan
