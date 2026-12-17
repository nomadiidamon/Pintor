/**
 * @file OpenGLDevice.cpp
 * @brief Implements the stub OpenGL device.
 */

#include "pintor/renderer/direct/gl/OpenGLDevice.hpp"

namespace pintor::renderer::direct::gl {

namespace {
Error NotImplemented() {
    return Error(ErrorCode::UnsupportedFeature,
                 "OpenGL backend is a stub in this build; not yet implemented.");
}
}

// --- OpenGLDevice ------------------------------------------------------------

OpenGLDevice::OpenGLDevice(const DeviceCreateInfo& createInfo) {
    m_deviceInfo.kind = BackendKind::OpenGL;
    m_deviceInfo.tier = BackendTier::Direct;
    m_deviceInfo.name = "OpenGL (stub)";
    m_deviceInfo.apiVersion = "OpenGL 4.6 (not yet initialized)";
    (void)createInfo;
}

OpenGLDevice::~OpenGLDevice() = default;

BackendKind OpenGLDevice::GetBackendKind() const noexcept { return BackendKind::OpenGL; }
const DeviceInfo& OpenGLDevice::GetDeviceInfo() const noexcept { return m_deviceInfo; }
const DeviceCapabilities& OpenGLDevice::GetCapabilities() const noexcept { return m_capabilities; }

Result<BufferHandle> OpenGLDevice::CreateBuffer(const BufferDesc&, BufferInitialData) {
    return NotImplemented();
}
Result<TextureHandle> OpenGLDevice::CreateTexture(const TextureDesc&) { return NotImplemented(); }
Result<SamplerHandle> OpenGLDevice::CreateSampler(const SamplerDesc&) { return NotImplemented(); }
Result<ShaderModuleHandle> OpenGLDevice::CreateShaderModule(const ShaderModuleDesc&) {
    return NotImplemented();
}
Result<PipelineHandle> OpenGLDevice::CreateGraphicsPipeline(const GraphicsPipelineDesc&) {
    return NotImplemented();
}
Result<PipelineHandle> OpenGLDevice::CreateComputePipeline(const ComputePipelineDesc&) {
    return NotImplemented();
}
Result<RenderPassHandle> OpenGLDevice::CreateRenderPass(const RenderPassDesc&) {
    return NotImplemented();
}
Result<FramebufferHandle> OpenGLDevice::CreateFramebuffer(const FramebufferDesc&) {
    return NotImplemented();
}

void OpenGLDevice::DestroyBuffer(BufferHandle) {}
void OpenGLDevice::DestroyTexture(TextureHandle) {}
void OpenGLDevice::DestroySampler(SamplerHandle) {}
void OpenGLDevice::DestroyShaderModule(ShaderModuleHandle) {}
void OpenGLDevice::DestroyPipeline(PipelineHandle) {}
void OpenGLDevice::DestroyRenderPass(RenderPassHandle) {}
void OpenGLDevice::DestroyFramebuffer(FramebufferHandle) {}

void* OpenGLDevice::MapBuffer(BufferHandle, std::uint64_t, std::uint64_t) { return nullptr; }
void OpenGLDevice::UnmapBuffer(BufferHandle) {}
VoidResult OpenGLDevice::WriteBuffer(BufferHandle, std::uint64_t, Span<const std::byte>) {
    return NotImplemented();
}

void OpenGLDevice::BeginFrame() {}
void OpenGLDevice::EndFrame() {}
void OpenGLDevice::WaitIdle() {}

ICommandRecorder& OpenGLDevice::AcquireCommandRecorder() { return m_recorder; }
void OpenGLDevice::Submit(ICommandRecorder&) {}

void* OpenGLDevice::GetNativeHandle() const noexcept { return nullptr; }

void OpenGLDevice::NotifySurfaceResized(Extent2D) {}
TextureHandle OpenGLDevice::GetCurrentBackbuffer() const noexcept { return {}; }

Result<RenderDevicePtr> CreateOpenGLDevice(const DeviceCreateInfo& createInfo) {
    return RenderDevicePtr{std::make_unique<OpenGLDevice>(createInfo)};
}

} // namespace pintor::renderer::direct::gl
