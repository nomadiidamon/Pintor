#include "pintor/renderer/core/types/Formats.hpp"

namespace pintor::renderer {

    bool IsDepthFormat(Format format) noexcept {
        switch (format) {
            case Format::D24_UNORM_S8_UINT:
            case Format::D32_FLOAT:
            case Format::D32_FLOAT_S8_UINT:
                return true;
            default:
                return false;
        }
    }

    bool IsStencilFormat(Format format) noexcept {
        switch (format) {
            case Format::D24_UNORM_S8_UINT:
            case Format::D32_FLOAT_S8_UINT:
                return true;
            default:
                return false;
        }
    }

    bool IsCompressedFormat(Format format) noexcept {
        switch (format) {
            case Format::BC1_UNORM:
            case Format::BC3_UNORM:
            case Format::BC7_UNORM:
                return true;
            default:
                return false;
        }
    }

    std::uint32_t BytesPerTexel(Format format) noexcept {
        switch (format) {
            case Format::R8_UNORM:           return 1;
            case Format::RG8_UNORM:          return 2;
            case Format::RGBA8_UNORM:
            case Format::RGBA8_SRGB:
            case Format::BGRA8_UNORM:
            case Format::BGRA8_SRGB:         return 4;
            case Format::R16_FLOAT:          return 2;
            case Format::RG16_FLOAT:         return 4;
            case Format::RGBA16_FLOAT:       return 8;
            case Format::R32_FLOAT:
            case Format::R32_UINT:           return 4;
            case Format::RG32_FLOAT:
            case Format::RG32_UINT:          return 8;
            case Format::RGB32_FLOAT:        return 12;
            case Format::RGBA32_FLOAT:
            case Format::RGBA32_UINT:        return 16;
            case Format::D24_UNORM_S8_UINT:  return 4;
            case Format::D32_FLOAT:          return 4;
            case Format::D32_FLOAT_S8_UINT:  return 8;
            default:                         return 0; // compressed / unknown
        }
    }

} // namespace pintor::renderer