/**
 * @file NVRHIDevice.cpp
 * @brief Implements the stub NVRHI device.
 */

#include "pintor/renderer/rhi/nvrhi_backend/NVRHIDevice.hpp"

namespace pintor::renderer::rhi::nvrhi_backend {

namespace {
Error NotImplemented() {
    return Error(ErrorCode::UnsupportedFeature, "NVRHI backend is a stub; this feature is not yet implemented.");
}
} // namespace

// ============================================================================
// NVRHIDevice
// ============================================================================

NVRHIDevice::NVRHIDevice(const DeviceCreateInfo&) {
    m_deviceInfo.kind = BackendKind::NVRHI;
    m_deviceInfo.tier = BackendTier::RHI;
    m_deviceInfo.name = "NVRHI (stub)";
    m_deviceInfo.apiVersion = "NVRHI (not yet initialized)";
}

NVRHIDevice::~NVRHIDevice() = default;

BackendKind NVRHIDevice::GetBackendKind() const noexcept { return BackendKind::NVRHI; }
const DeviceInfo& NVRHIDevice::GetDeviceInfo() const noexcept { return m_deviceInfo; }
const DeviceCapabilities& NVRHIDevice::GetCapabilities() const noexcept { return m_capabilities; }

Result<BufferHandle> NVRHIDevice::CreateBuffer(const BufferDesc&, BufferInitialData) {
    return Result<BufferHandle>(NotImplemented());
}
Result<TextureHandle> NVRHIDevice::CreateTexture(const TextureDesc&) {
    return Result<TextureHandle>(NotImplemented());
}
Result<SamplerHandle> NVRHIDevice::CreateSampler(const SamplerDesc&) {
    return Result<SamplerHandle>(NotImplemented());
}
Result<ShaderModuleHandle> NVRHIDevice::CreateShaderModule(const ShaderModuleDesc&) {
    return Result<ShaderModuleHandle>(NotImplemented());
}
Result<PipelineHandle> NVRHIDevice::CreateGraphicsPipeline(const GraphicsPipelineDesc&) {
    return Result<PipelineHandle>(NotImplemented());
}
Result<PipelineHandle> NVRHIDevice::CreateComputePipeline(const ComputePipelineDesc&) {
    return Result<PipelineHandle>(NotImplemented());
}
Result<RenderPassHandle> NVRHIDevice::CreateRenderPass(const RenderPassDesc&) {
    return Result<RenderPassHandle>(NotImplemented());
}
Result<FramebufferHandle> NVRHIDevice::CreateFramebuffer(const FramebufferDesc&) {
    return Result<FramebufferHandle>(NotImplemented());
}

void NVRHIDevice::DestroyBuffer(BufferHandle) {}
void NVRHIDevice::DestroyTexture(TextureHandle) {}
void NVRHIDevice::DestroySampler(SamplerHandle) {}
void NVRHIDevice::DestroyShaderModule(ShaderModuleHandle) {}
void NVRHIDevice::DestroyPipeline(PipelineHandle) {}
void NVRHIDevice::DestroyRenderPass(RenderPassHandle) {}
void NVRHIDevice::DestroyFramebuffer(FramebufferHandle) {}

void* NVRHIDevice::MapBuffer(BufferHandle, std::uint64_t, std::uint64_t) { return nullptr; }
void NVRHIDevice::UnmapBuffer(BufferHandle) {}
VoidResult NVRHIDevice::WriteBuffer(BufferHandle, std::uint64_t, Span<const std::byte>) {
    return VoidResult(NotImplemented());
}

void NVRHIDevice::BeginFrame() {}
void NVRHIDevice::EndFrame() {}
void NVRHIDevice::WaitIdle() {}

ICommandRecorder& NVRHIDevice::AcquireCommandRecorder() { return m_recorder; }
void NVRHIDevice::Submit(ICommandRecorder&) {}

void* NVRHIDevice::GetNativeHandle() const noexcept { return nullptr; }

TextureHandle NVRHIDevice::GetCurrentBackbuffer() const noexcept { return TextureHandle{}; }

Result<RenderDevicePtr> CreateNVRHIDevice(const DeviceCreateInfo& createInfo) {
    return Result<RenderDevicePtr>(RenderDevicePtr(new NVRHIDevice(createInfo)));
}

} // namespace pintor::renderer::rhi::nvrhi_backend
