/**
 * @file Handles.hpp
 * @brief Strongly typed resource handles.
 * @details This file defines generation-checked handles and resource-specific
 * tag types used to prevent handles for different resources from being mixed.
 */

#pragma once

#include <cstdint>

namespace pintor::renderer {

    /**
     * @defgroup RendererHandles Resource handles
     * @brief Strongly typed, generation-checked resource handles.
     * @details Each resource type receives a distinct Handle specialization,
     * preventing handles for different resources from being mixed accidentally.
     * @{
     */

    /**
     * @struct Handle
     * @brief Identifies a resource instance and its generation.
     * @tparam Tag The resource-specific tag that gives the handle its type.
     * @details The index identifies a slot in a resource table. The generation
     * distinguishes a replacement resource that uses the same slot.
     */
    template <typename Tag>
    struct Handle {
        /// @brief Index of the resource slot.
        std::uint32_t index = 0;
        /// @brief Generation of the resource occupying the slot.
        std::uint32_t generation = 0;

        /**
         * @brief Checks whether this handle identifies a resource.
         * @return True when the generation is nonzero.
         */
        constexpr bool IsValid() const noexcept { return generation != 0; }

        /**
         * @brief Checks whether two handles identify the same resource.
         * @param other The handle to compare.
         * @return True when both handle fields match.
         */
        constexpr bool operator==(const Handle& other) const noexcept {
            return index == other.index && generation == other.generation;
        }

        /**
         * @brief Checks whether two handles identify different resources.
         * @param other The handle to compare.
         * @return True when at least one handle field differs.
         */
        constexpr bool operator!=(const Handle& other) const noexcept {
            return !(*this == other);
        }
    };

    /** @struct BufferTag @brief Tag type for buffer handles. */
    struct BufferTag {};
    /** @struct TextureTag @brief Tag type for texture handles. */
    struct TextureTag {};
    /** @struct SamplerTag @brief Tag type for sampler handles. */
    struct SamplerTag {};
    /** @struct ShaderModuleTag @brief Tag type for shader module handles. */
    struct ShaderModuleTag {};
    /** @struct PipelineTag @brief Tag type for pipeline handles. */
    struct PipelineTag {};
    /** @struct RenderPassTag @brief Tag type for render pass handles. */
    struct RenderPassTag {};
    /** @struct FramebufferTag @brief Tag type for framebuffer handles. */
    struct FramebufferTag {};
    /** @struct DescriptorSetTag @brief Tag type for descriptor set handles. */
    struct DescriptorSetTag {};

    /// @brief Handle used to identify a buffer.
    using BufferHandle = Handle<BufferTag>;
    /// @brief Handle used to identify a texture.
    using TextureHandle = Handle<TextureTag>;
    /// @brief Handle used to identify a sampler.
    using SamplerHandle = Handle<SamplerTag>;
    /// @brief Handle used to identify a shader module.
    using ShaderModuleHandle = Handle<ShaderModuleTag>;
    /// @brief Handle used to identify a pipeline.
    using PipelineHandle = Handle<PipelineTag>;
    /// @brief Handle used to identify a render pass.
    using RenderPassHandle = Handle<RenderPassTag>;
    /// @brief Handle used to identify a framebuffer.
    using FramebufferHandle = Handle<FramebufferTag>;
    /// @brief Handle used to identify a descriptor set.
    using DescriptorSetHandle = Handle<DescriptorSetTag>;

    /** @} */

} // namespace pintor::renderer
