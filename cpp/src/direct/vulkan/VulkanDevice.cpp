/**
 * @file VulkanDevice.cpp
 * @brief Implements the stub Vulkan device.
 */

#include "pintor/renderer/direct/vulkan/VulkanDevice.hpp"

namespace pintor::renderer::direct::vulkan {

namespace {
Error NotImplemented() {
    return Error(ErrorCode::UnsupportedFeature,
                 "Vulkan backend is a stub in this build; not yet implemented.");
}
}

// --- VulkanDevice ------------------------------------------------------------

VulkanDevice::VulkanDevice(const DeviceCreateInfo& createInfo) {
    m_deviceInfo.kind = BackendKind::Vulkan;
    m_deviceInfo.tier = BackendTier::Direct;
    m_deviceInfo.name = "Vulkan (stub)";
    m_deviceInfo.apiVersion = "Vulkan 1.3 (not yet initialized)";
    (void)createInfo;
}

VulkanDevice::~VulkanDevice() = default;

BackendKind VulkanDevice::GetBackendKind() const noexcept { return BackendKind::Vulkan; }
const DeviceInfo& VulkanDevice::GetDeviceInfo() const noexcept { return m_deviceInfo; }
const DeviceCapabilities& VulkanDevice::GetCapabilities() const noexcept { return m_capabilities; }

Result<BufferHandle> VulkanDevice::CreateBuffer(const BufferDesc&, BufferInitialData) {
    return NotImplemented();
}
Result<TextureHandle> VulkanDevice::CreateTexture(const TextureDesc&) { return NotImplemented(); }
Result<SamplerHandle> VulkanDevice::CreateSampler(const SamplerDesc&) { return NotImplemented(); }
Result<ShaderModuleHandle> VulkanDevice::CreateShaderModule(const ShaderModuleDesc&) {
    return NotImplemented();
}
Result<PipelineHandle> VulkanDevice::CreateGraphicsPipeline(const GraphicsPipelineDesc&) {
    return NotImplemented();
}
Result<PipelineHandle> VulkanDevice::CreateComputePipeline(const ComputePipelineDesc&) {
    return NotImplemented();
}
Result<RenderPassHandle> VulkanDevice::CreateRenderPass(const RenderPassDesc&) {
    return NotImplemented();
}
Result<FramebufferHandle> VulkanDevice::CreateFramebuffer(const FramebufferDesc&) {
    return NotImplemented();
}

void VulkanDevice::DestroyBuffer(BufferHandle) {}
void VulkanDevice::DestroyTexture(TextureHandle) {}
void VulkanDevice::DestroySampler(SamplerHandle) {}
void VulkanDevice::DestroyShaderModule(ShaderModuleHandle) {}
void VulkanDevice::DestroyPipeline(PipelineHandle) {}
void VulkanDevice::DestroyRenderPass(RenderPassHandle) {}
void VulkanDevice::DestroyFramebuffer(FramebufferHandle) {}

void* VulkanDevice::MapBuffer(BufferHandle, std::uint64_t, std::uint64_t) { return nullptr; }
void VulkanDevice::UnmapBuffer(BufferHandle) {}
VoidResult VulkanDevice::WriteBuffer(BufferHandle, std::uint64_t, Span<const std::byte>) {
    return NotImplemented();
}

void VulkanDevice::BeginFrame() {}
void VulkanDevice::EndFrame() {}
void VulkanDevice::WaitIdle() {}

ICommandRecorder& VulkanDevice::AcquireCommandRecorder() { return m_recorder; }
void VulkanDevice::Submit(ICommandRecorder&) {}

void* VulkanDevice::GetNativeHandle() const noexcept { return nullptr; }

void VulkanDevice::NotifySurfaceResized(Extent2D) {}
TextureHandle VulkanDevice::GetCurrentBackbuffer() const noexcept { return {}; }

Result<RenderDevicePtr> CreateVulkanDevice(const DeviceCreateInfo& createInfo) {
    return RenderDevicePtr{std::make_unique<VulkanDevice>(createInfo)};
}

} // namespace pintor::renderer::direct::vulkan
