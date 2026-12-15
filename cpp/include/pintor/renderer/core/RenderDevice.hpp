/**
 * @file RenderDevice.hpp
 * @brief Core renderer-device interface and device configuration types.
 * @details IRenderDevice is the root interface for resource creation, lifetime
 * management, capability queries, frame lifecycle, and command submission.
 * Backend-specific interfaces add native escape hatches only.
 */

#pragma once

#include <memory>
#include <string>
#include <string_view>

#include "pintor/renderer/core/Span.hpp"
#include "pintor/renderer/core/Types.hpp"
#include "pintor/renderer/core/ResourceDesc.hpp"
#include "pintor/renderer/core/Result.hpp"
#include "pintor/renderer/RenderSurfaceProvider.hpp"

namespace pintor::renderer {

/** @brief Records commands for a render device. */
class ICommandRecorder;

/**
 * @struct DeviceCreateInfo
 * @brief Parameters used to construct any direct or RHI renderer backend.
 * @details This structure is declared in the core tier so backend
 * implementation headers can accept it without including DeviceFactory.hpp.
 */
struct DeviceCreateInfo {
    /// @brief Graphics backend implementation to construct.
    BackendKind backend = BackendKind::OpenGL;

    /// @brief Optional host-window and graphics-surface provider.
    const IRenderSurfaceProvider* surfaceProvider = nullptr;

    /// @brief Enables backend validation layers or validation diagnostics.
    bool enableValidation = false;
    /// @brief Enables debug groups and resource object naming.
    bool enableDebugMarkers = true;
    /// @brief Application name exposed to the graphics backend.
    std::string applicationName = "pintor-renderer-app";
};

/**
 * @struct DeviceCapabilities
 * @brief Optional features and limits supported by a render device.
 * @details Applications should query these values before relying on optional
 * features so behavior can degrade gracefully across backends.
 */
struct DeviceCapabilities {
    /// @brief Whether compute shaders are supported.
    bool computeShaders = false;
    /// @brief Whether geometry shaders are supported.
    bool geometryShaders = false;
    /// @brief Whether tessellation shaders are supported.
    bool tessellationShaders = false;
    /// @brief Whether anisotropic texture filtering is supported.
    bool anisotropicFiltering = false;
    /// @brief Maximum number of simultaneous color attachments.
    std::uint32_t maxColorAttachments = 4;
    /// @brief Maximum supported two-dimensional texture width or height.
    std::uint32_t maxTextureDimension2D = 4096;
    /// @brief Maximum number of descriptor sets that may be bound.
    std::uint32_t maxBoundDescriptorSets = 4;
    /// @brief Maximum supported sampler anisotropy.
    float maxSamplerAnisotropy = 1.0f;
};

/**
 * @struct DeviceInfo
 * @brief Identifies a render device and reports backend and version data.
 */
struct DeviceInfo {
    /// @brief Concrete graphics backend used by the device.
    BackendKind kind = BackendKind::Unknown;
    /// @brief Direct or RHI implementation tier.
    BackendTier tier = BackendTier::Direct;
    /// @brief Human-readable device or adapter name.
    std::string name;
    /// @brief Backend or graphics-driver version string.
    std::string driverVersion;
    /// @brief Graphics API version and, where applicable, RHI version string.
    std::string apiVersion;
};

/**
 * @class IRenderDevice
 * @brief Root interface for resource management and command submission.
 * @details Resource creation, destruction, mapping, frame lifecycle, and
 * native access are common across renderer tiers. Command recording is
 * provided through ICommandRecorder.
 */
class IRenderDevice {
public:
    /// @brief Destroys the render device.
    virtual ~IRenderDevice() = default;

    /** @name Identity and capabilities */
    /** @{ */

    /**
     * @brief Returns the concrete graphics backend kind.
     * @return Selected backend implementation.
     */
    virtual BackendKind GetBackendKind() const noexcept = 0;

    /**
     * @brief Returns the implementation tier.
     * @return Direct or RHI backend tier.
     */
    virtual BackendTier GetBackendTier() const noexcept = 0;

    /**
     * @brief Returns identity and version information for this device.
     * @return Device information owned by the render device.
     */
    virtual const DeviceInfo& GetDeviceInfo() const noexcept = 0;

    /**
     * @brief Returns optional features and limits supported by this device.
     * @return Device capabilities owned by the render device.
     */
    virtual const DeviceCapabilities& GetCapabilities() const noexcept = 0;
    /** @} */

    /** @name Resource creation */
    /** @{ */

    /**
     * @brief Creates a buffer.
     * @param desc Buffer size, usage, memory access, and debug name.
     * @param initialData Optional initial contents to upload.
     * @return A buffer handle on success or an error on failure.
     * @details The operation is synchronous from the caller's perspective.
     */
    virtual Result<BufferHandle> CreateBuffer(const BufferDesc& desc,
                                               BufferInitialData initialData = {}) = 0;

    /**
     * @brief Creates a texture.
     * @param desc Texture dimensions, format, usage, and debug name.
     * @return A texture handle on success or an error on failure.
     */
    virtual Result<TextureHandle> CreateTexture(const TextureDesc& desc) = 0;

    /**
     * @brief Creates a sampler.
     * @param desc Sampler filtering, addressing, and mip settings.
     * @return A sampler handle on success or an error on failure.
     */
    virtual Result<SamplerHandle> CreateSampler(const SamplerDesc& desc) = 0;

    /**
     * @brief Creates a shader module.
     * @param desc Shader source or bytecode and entry-point information.
     * @return A shader-module handle on success or an error on failure.
     */
    virtual Result<ShaderModuleHandle> CreateShaderModule(const ShaderModuleDesc& desc) = 0;

    /**
     * @brief Creates a graphics pipeline.
     * @param desc Graphics pipeline state and shader configuration.
     * @return A pipeline handle on success or an error on failure.
     */
    virtual Result<PipelineHandle> CreateGraphicsPipeline(const GraphicsPipelineDesc& desc) = 0;

    /**
     * @brief Creates a compute pipeline.
     * @param desc Compute pipeline state and shader configuration.
     * @return A pipeline handle on success or an error on failure.
     */
    virtual Result<PipelineHandle> CreateComputePipeline(const ComputePipelineDesc& desc) = 0;

    /**
     * @brief Creates a render pass description.
     * @param desc Render-pass attachments and subpass configuration.
     * @return A render-pass handle on success or an error on failure.
     */
    virtual Result<RenderPassHandle> CreateRenderPass(const RenderPassDesc& desc) = 0;

    /**
     * @brief Creates a framebuffer.
     * @param desc Framebuffer dimensions and attachment bindings.
     * @return A framebuffer handle on success or an error on failure.
     */
    virtual Result<FramebufferHandle> CreateFramebuffer(const FramebufferDesc& desc) = 0;
    /** @} */

    /** @name Resource destruction */
    /** @{ */

    /**
     * @brief Releases a buffer.
     * @param handle Buffer handle to release.
     */
    virtual void DestroyBuffer(BufferHandle handle) = 0;
    /**
     * @brief Releases a texture.
     * @param handle Texture handle to release.
     */
    virtual void DestroyTexture(TextureHandle handle) = 0;
    /**
     * @brief Releases a sampler.
     * @param handle Sampler handle to release.
     */
    virtual void DestroySampler(SamplerHandle handle) = 0;
    /**
     * @brief Releases a shader module.
     * @param handle Shader-module handle to release.
     */
    virtual void DestroyShaderModule(ShaderModuleHandle handle) = 0;
    /**
     * @brief Releases a pipeline.
     * @param handle Pipeline handle to release.
     */
    virtual void DestroyPipeline(PipelineHandle handle) = 0;
    /**
     * @brief Releases a render pass.
     * @param handle Render-pass handle to release.
     */
    virtual void DestroyRenderPass(RenderPassHandle handle) = 0;
    /**
     * @brief Releases a framebuffer.
     * @param handle Framebuffer handle to release.
     */
    virtual void DestroyFramebuffer(FramebufferHandle handle) = 0;
    /** @} */

    /** @name Resource data access */
    /** @{ */

    /**
     * @brief Maps a CPU-visible buffer region into host address space.
     * @param handle Buffer handle to map.
     * @param offset Byte offset within the buffer.
     * @param size Number of bytes to map.
     * @return A host pointer on success, or null for an inaccessible or invalid
     * buffer.
     * @details Supported primarily for HostVisible or HostReadback buffers.
     * Mapping DeviceLocal or invalid buffers may return null.
     */
    virtual void* MapBuffer(BufferHandle handle, std::uint64_t offset, std::uint64_t size) = 0;

    /**
     * @brief Releases a mapping previously returned by MapBuffer().
     * @param handle Buffer handle whose mapping is released.
     */
    virtual void UnmapBuffer(BufferHandle handle) = 0;

    /**
     * @brief Writes bytes to a buffer.
     * @param handle Destination buffer handle.
     * @param offset Byte offset into the buffer.
     * @param data Bytes to write.
     * @return A successful result or a buffer-write error.
     * @details This convenience path is intended for small, infrequent uploads
     * to DeviceLocal buffers. Backends may use an internal staging buffer.
     */
    virtual VoidResult WriteBuffer(BufferHandle handle, std::uint64_t offset,
                                    Span<const std::byte> data) = 0;
    /** @} */

    /** @name Frame lifecycle */
    /** @{ */

    /**
     * @brief Begins recording resources and operations for a new frame.
     * @details This scope includes per-frame resource reclamation and, for
     * swapchain-owning devices, surface acquisition.
     */
    virtual void BeginFrame() = 0;

    /**
     * @brief Ends the current frame.
     * @details For swapchain-owning devices, this operation may present the
     * current swapchain image.
     */
    virtual void EndFrame() = 0;

    /**
     * @brief Blocks until all submitted GPU work has completed.
     * @details Use sparingly for shutdown or swapchain/resource resizing, not
     * as a normal per-frame synchronization operation.
     */
    virtual void WaitIdle() = 0;
    /** @} */

    /** @name Command recording and submission */
    /** @{ */

    /**
     * @brief Acquires a command recorder for the current frame.
     * @return A recorder owned by the device.
     * @pre BeginFrame() must have been called.
     * @warning The returned reference is valid only until EndFrame().
     */
    virtual ICommandRecorder& AcquireCommandRecorder() = 0;

    /**
     * @brief Submits a recorded command recorder for GPU execution.
     * @param recorder Recorder whose commands are ready to submit.
     * @details Direct backends typically submit one recorder per frame. RHI
     * backends may batch multiple recorders into one submission.
     */
    virtual void Submit(ICommandRecorder& recorder) = 0;
    /** @} */

    /** @name Native escape hatch */
    /** @{ */

    /**
     * @brief Returns a backend-specific native device handle.
     * @return An opaque pointer interpreted according to GetBackendKind().
     * @details Concrete pointers may include a VkDevice, ID3D12Device, or
     * NVRHI device implementation.
     * @warning Using this handle ties calling code to a specific backend.
     * Callers should prefer the portable interface wherever possible.
     */
    virtual void* GetNativeHandle() const noexcept = 0;
    /** @} */
};

/**
 * @brief Owning pointer used to create and retain a render device.
 */
using RenderDevicePtr = std::unique_ptr<IRenderDevice>;

} // namespace pintor::renderer
