/**
 * @file Geometry.hpp
 * @brief Small geometry and clear-value structures.
 * @details This file defines extents, offsets, viewports, rectangles, and clear
 * values used throughout the renderer.
 */

#pragma once

#include <cstdint>

namespace pintor::renderer {

    /**
     * @defgroup CommonGeometryTypes Common geometry types
     * @brief Small structures used for rectangles, viewport areas, and clear values.
     * @{
     */

    /**
     * @struct Extent2D
     * @brief Two-dimensional width and height.
     */
    struct Extent2D {
        /// @brief Width in pixels or texels.
        std::uint32_t width = 0;
        /// @brief Height in pixels or texels.
        std::uint32_t height = 0;
    };

    /**
     * @struct Extent3D
     * @brief Three-dimensional width, height, and depth.
     */
    struct Extent3D {
        /// @brief Width in pixels or texels.
        std::uint32_t width = 0;
        /// @brief Height in pixels or texels.
        std::uint32_t height = 0;
        /// @brief Depth in pixels or texels.
        std::uint32_t depth = 1;
    };

    /**
     * @struct Offset2D
     * @brief Two-dimensional integer offset.
     */
    struct Offset2D {
        /// @brief Horizontal offset.
        std::int32_t x = 0;
        /// @brief Vertical offset.
        std::int32_t y = 0;
    };

    /**
     * @struct Offset3D
     * @brief Three-dimensional integer offset.
     */
    struct Offset3D {
        /// @brief Horizontal offset.
        std::int32_t x = 0;
        /// @brief Vertical offset.
        std::int32_t y = 0;
        /// @brief Depth offset.
        std::int32_t z = 0;
    };

    /**
     * @struct Viewport
     * @brief Defines a viewport rectangle and depth range.
     */
    struct Viewport {
        /// @brief Horizontal position of the viewport.
        float x = 0.0f;
        /// @brief Vertical position of the viewport.
        float y = 0.0f;
        /// @brief Width of the viewport.
        float width = 0.0f;
        /// @brief Height of the viewport.
        float height = 0.0f;
        /// @brief Minimum depth value.
        float minDepth = 0.0f;
        /// @brief Maximum depth value.
        float maxDepth = 1.0f;
    };

    /**
     * @struct ScissorRect
     * @brief Defines a scissor rectangle with an offset and extent.
     */
    struct ScissorRect {
        /// @brief Position of the scissor rectangle.
        Offset2D offset;
        /// @brief Size of the scissor rectangle.
        Extent2D extent;
    };

    /**
     * @struct ClearColor
     * @brief Four floating-point components used to clear a color target.
     */
    struct ClearColor {
        /// @brief Red component.
        float r = 0.0f;
        /// @brief Green component.
        float g = 0.0f;
        /// @brief Blue component.
        float b = 0.0f;
        /// @brief Alpha component.
        float a = 1.0f;
    };

    /**
     * @struct ClearDepthStencil
     * @brief Values used to clear depth and stencil attachments.
     */
    struct ClearDepthStencil {
        /// @brief Depth value used by the clear operation.
        float depth = 1.0f;
        /// @brief Stencil value used by the clear operation.
        std::uint32_t stencil = 0;
    };

    /**
     * @struct Rect2D
     * @brief A two-dimensional rectangle defined by an offset and extent.
     */
    struct Rect2D {
        /// @brief Position of the rectangle.
        Offset2D offset;
        /// @brief Size of the rectangle.
        Extent2D extent;
    };

    /** @} */

} // namespace pintor::renderer
