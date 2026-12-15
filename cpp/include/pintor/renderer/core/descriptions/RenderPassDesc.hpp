/**
 * @file RenderPassDesc.hpp
 * @brief Render pass and framebuffer descriptors.
 */

#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "pintor/renderer/core/types/Formats.hpp"
#include "pintor/renderer/core/types/Geometry.hpp"
#include "pintor/renderer/core/types/Handles.hpp"

namespace pintor::renderer {

    /**
     * @defgroup RenderPassDescriptors Render pass and framebuffer descriptors
     * @brief Descriptions for render targets and framebuffer compositions.
     * @ingroup ResourceDescriptors
     * @details Direct backends use these structures directly. RHI backends may
     * synthesize them internally from dynamic rendering calls.
     * @{
     */

    /**
     * @enum LoadOp
     * @brief Identifies how an attachment is initialized at render pass start.
     */
    enum class LoadOp : std::uint8_t {
        /// @brief Preserve the existing contents.
        Load = 0,
        /// @brief Clear the attachment before rendering.
        Clear,
        /// @brief Ignore the existing contents.
        DontCare
    };

    /**
     * @enum StoreOp
     * @brief Identifies how an attachment is retained at render pass end.
     */
    enum class StoreOp : std::uint8_t {
        /// @brief Store the rendered contents.
        Store = 0,
        /// @brief Discard the rendered contents.
        DontCare
    };

    /**
     * @struct AttachmentDesc
     * @brief Describes a render pass color or depth attachment.
     */
    struct AttachmentDesc {
        /// @brief Pixel format of the attachment.
        Format format = Format::Unknown;
        /// @brief Action performed when the render pass begins.
        LoadOp loadOp = LoadOp::Clear;
        /// @brief Action performed when the render pass ends.
        StoreOp storeOp = StoreOp::Store;
        /// @brief MSAA sample count.
        std::uint32_t sampleCount = 1;
    };

    /**
     * @struct RenderPassDesc
     * @brief Describes the attachments used by a render pass.
     */
    struct RenderPassDesc {
        /// @brief Color attachments rendered by the pass.
        std::vector<AttachmentDesc> colorAttachments;
        /// @brief Whether the pass includes a depth attachment.
        bool hasDepthAttachment = false;
        /// @brief Depth attachment description when present.
        AttachmentDesc depthAttachment;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /**
     * @struct FramebufferDesc
     * @brief Describes the resource images used by a render pass.
     */
    struct FramebufferDesc {
        /// @brief Render pass whose attachment layout this framebuffer satisfies.
        RenderPassHandle renderPass;
        /// @brief Textures used for color attachments.
        std::vector<TextureHandle> colorAttachments;
        /// @brief Texture used for the depth attachment. It is invalid when unused.
        TextureHandle depthAttachment;
        /// @brief Framebuffer width and height.
        Extent2D extent;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /** @} */

} // namespace pintor::renderer
