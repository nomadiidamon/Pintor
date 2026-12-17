#include "pintor/renderer/core/DeviceFactory.hpp"

#include <array>
#include <cstddef>
#include <string>

// Each backend's implementation header is only included (and its creation
// function only called) when the corresponding PINTOR_RENDERER_ENABLE_*
// macro is defined by the build (see premake5.lua). This keeps the library
// usable with only the backends you actually want linked in, e.g. a
// Vulkan-only dedicated server build that never pulls in GL or NVRHI.

#if defined(PINTOR_RENDERER_ENABLE_OPENGL)
#include "pintor/renderer/direct/gl/OpenGLDevice.hpp"
#endif

#if defined(PINTOR_RENDERER_ENABLE_VULKAN)
#include "pintor/renderer/direct/vulkan/VulkanDevice.hpp"
#endif

#if defined(PINTOR_RENDERER_ENABLE_NVRHI)
#include "pintor/renderer/rhi/nvrhi_backend/NVRHIDevice.hpp"
#endif

namespace pintor::renderer {

namespace {

// Populated once at static-init time based on which PINTOR_RENDERER_ENABLE_*
// macros were defined for this translation unit.
struct AvailableBackends {
    std::array<BackendKind, 3> kinds{};
    std::size_t count = 0;
};

AvailableBackends ComputeAvailableBackends() {
    AvailableBackends available;
#if defined(PINTOR_RENDERER_ENABLE_OPENGL)
    available.kinds[available.count++] = BackendKind::OpenGL;
#endif
#if defined(PINTOR_RENDERER_ENABLE_VULKAN)
    available.kinds[available.count++] = BackendKind::Vulkan;
#endif
#if defined(PINTOR_RENDERER_ENABLE_NVRHI)
    available.kinds[available.count++] = BackendKind::NVRHI;
#endif
    return available;
}

} // namespace

Result<RenderDevicePtr> CreateRenderDevice(const DeviceCreateInfo& createInfo) {
    switch (createInfo.backend) {
#if defined(PINTOR_RENDERER_ENABLE_OPENGL)
        case BackendKind::OpenGL:
            return direct::gl::CreateOpenGLDevice(createInfo);
#endif
#if defined(PINTOR_RENDERER_ENABLE_VULKAN)
        case BackendKind::Vulkan:
            return direct::vulkan::CreateVulkanDevice(createInfo);
#endif
#if defined(PINTOR_RENDERER_ENABLE_NVRHI)
        case BackendKind::NVRHI:
            return rhi::nvrhi_backend::CreateNVRHIDevice(createInfo);
#endif
        default:
            return Error(ErrorCode::UnsupportedBackend,
                         "Backend '" + std::string(ToString(createInfo.backend)) +
                             "' was not compiled into this pintor-renderer build. "
                             "Enable it via the matching PINTOR_RENDERER_ENABLE_* "
                             "premake option.");
    }
}

Span<const BackendKind> GetAvailableBackends() noexcept {
    static const AvailableBackends available = ComputeAvailableBackends();
    return Span<const BackendKind>(available.kinds.data(), available.count);
}

} // namespace pintor::renderer
