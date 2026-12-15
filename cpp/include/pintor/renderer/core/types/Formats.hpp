/**
 * @file Formats.hpp
 * @brief Portable pixel and depth format definitions.
 * @details This file provides format enumeration values and helpers for
 * identifying depth, stencil, compressed, and texel-layout properties.
 */

#pragma once

#include <cstdint>

namespace pintor::renderer {

    /**
     * @defgroup PixelFormats Pixel formats
     * @brief Portable pixel and depth format definitions.
     * @{
     */

    /**
     * @enum Format
     * @brief Describes the data layout of a texel or pixel.
     */
    enum class Format : std::uint16_t {
        /// @brief An unspecified or unsupported format.
        Unknown = 0,

        R8_UNORM, RG8_UNORM, RGBA8_UNORM, RGBA8_SRGB,
        BGRA8_UNORM, BGRA8_SRGB,

        R16_FLOAT, RG16_FLOAT, RGBA16_FLOAT,

        R32_FLOAT, RG32_FLOAT, RGB32_FLOAT, RGBA32_FLOAT,

        R32_UINT, RG32_UINT, RGBA32_UINT,

        D24_UNORM_S8_UINT,
        D32_FLOAT,
        D32_FLOAT_S8_UINT,

        BC1_UNORM,
        BC3_UNORM,
        BC7_UNORM,
    };

    /**
     * @brief Checks whether a format contains a depth component.
     * @param format Format to inspect.
     * @return True for depth formats.
     */
    bool IsDepthFormat(Format format) noexcept;

    /**
     * @brief Checks whether a format contains a stencil component.
     * @param format Format to inspect.
     * @return True for stencil formats.
     */
    bool IsStencilFormat(Format format) noexcept;

    /**
     * @brief Checks whether a format uses block compression.
     * @param format Format to inspect.
     * @return True for compressed formats.
     */
    bool IsCompressedFormat(Format format) noexcept;

    /**
     * @brief Gets the number of bytes in an uncompressed texel.
     * @param format Format to inspect.
     * @return Bytes per texel, or zero for compressed or unknown formats.
     */
    std::uint32_t BytesPerTexel(Format format) noexcept;

    /** @} */

} // namespace pintor::renderer
