#include "pintor/renderer/core/types/Backend.hpp"

namespace pintor::renderer {

    std::string_view ToString(BackendKind kind) noexcept {
        switch (kind) {
            case BackendKind::Unknown: return "Unknown";
            case BackendKind::OpenGL:  return "OpenGL";
            case BackendKind::Vulkan:  return "Vulkan";
            case BackendKind::D3D12:   return "D3D12";
            case BackendKind::Metal:   return "Metal";
            case BackendKind::NVRHI:   return "NVRHI";
        }
        return "Unknown";
    }

    std::string_view ToString(BackendTier tier) noexcept {
        switch (tier) {
            case BackendTier::Direct: return "Direct";
            case BackendTier::RHI:    return "RHI";
        }
        return "Direct";
    }

} // namespace pintor::renderer