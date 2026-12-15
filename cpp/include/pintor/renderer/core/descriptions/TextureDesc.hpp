/**
 * @file TextureDesc.hpp
 * @brief Texture and sampler creation descriptors.
 */

#pragma once

#include <cstdint>
#include <string>

#include "pintor/renderer/core/types/Formats.hpp"
#include "pintor/renderer/core/types/Geometry.hpp"
#include "pintor/renderer/core/types/PipelineState.hpp"
#include "pintor/renderer/core/types/ResourceUsage.hpp"

namespace pintor::renderer {

    /**
     * @defgroup TextureDescriptors Texture and sampler descriptors
     * @brief Descriptions for texture and sampler creation.
     * @ingroup ResourceDescriptors
     * @{
     */

    /**
     * @enum TextureDimension
     * @brief Identifies a texture's dimensional shape.
     */
    enum class TextureDimension : std::uint8_t {
        /// @brief One-dimensional texture.
        Texture1D,
        /// @brief Two-dimensional texture.
        Texture2D,
        /// @brief Three-dimensional texture.
        Texture3D,
        /// @brief Cube texture with six faces.
        TextureCube
    };

    /**
     * @struct TextureDesc
     * @brief Describes a texture to create.
     */
    struct TextureDesc {
        /// @brief Texture dimensional shape.
        TextureDimension dimension = TextureDimension::Texture2D;
        /// @brief Width, height, and depth or array size.
        Extent3D extent{1, 1, 1};
        /// @brief Texel format.
        Format format = Format::RGBA8_UNORM;
        /// @brief Operations for which the texture may be used.
        TextureUsage usage = TextureUsage::Sampled;
        /// @brief Number of mip levels.
        std::uint32_t mipLevels = 1;
        /// @brief Number of array layers.
        std::uint32_t arrayLayers = 1;
        /// @brief MSAA sample count. One means no multisampling.
        std::uint32_t sampleCount = 1;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /**
     * @enum Filter
     * @brief Identifies a texture sampling filter.
     */
    enum class Filter : std::uint8_t { Nearest = 0, Linear };

    /**
     * @enum AddressMode
     * @brief Identifies behavior for texture coordinates outside the image.
     */
    enum class AddressMode : std::uint8_t {
        Repeat = 0,
        MirroredRepeat,
        ClampToEdge,
        ClampToBorder
    };

    /**
     * @struct SamplerDesc
     * @brief Describes a texture sampler to create.
     */
    struct SamplerDesc {
        /// @brief Filter used when minification is required.
        Filter minFilter = Filter::Linear;
        /// @brief Filter used when magnification is required.
        Filter magFilter = Filter::Linear;
        /// @brief Filter used between mip levels.
        Filter mipFilter = Filter::Linear;
        /// @brief Address behavior for the U texture coordinate.
        AddressMode addressU = AddressMode::Repeat;
        /// @brief Address behavior for the V texture coordinate.
        AddressMode addressV = AddressMode::Repeat;
        /// @brief Address behavior for the W texture coordinate.
        AddressMode addressW = AddressMode::Repeat;
        /// @brief Maximum anisotropy level.
        float maxAnisotropy = 1.0f;
        /// @brief Comparison operation used for depth samplers.
        CompareOp compareOp = CompareOp::Always;
        /// @brief Enables texture comparison sampling.
        bool enableCompare = false;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /** @} */

} // namespace pintor::renderer
