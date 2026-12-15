/**
 * @file PipelineState.hpp
 * @brief Portable graphics pipeline state types.
 * @details This file defines primitive assembly, rasterization, depth,
 * blending, shader stage, and index format values.
 */

#pragma once

#include <cstdint>

namespace pintor::renderer {

    /**
     * @defgroup PipelineState Pipeline state
     * @brief Portable values used to describe graphics pipeline state.
     * @{
     */

    /**
     * @enum PrimitiveTopology
     * @brief Defines how vertices are assembled into primitives.
     */
    enum class PrimitiveTopology : std::uint8_t {
        PointList = 0,
        LineList,
        LineStrip,
        TriangleList,
        TriangleStrip,
    };

    /// @enum CullMode @brief Defines which triangle faces are discarded.
    enum class CullMode : std::uint8_t { None = 0, Front, Back };
    /// @enum FrontFace @brief Defines the winding direction treated as front-facing.
    enum class FrontFace : std::uint8_t { CounterClockwise = 0, Clockwise };
    /// @enum CompareOp @brief Defines a depth or stencil comparison operation.
    enum class CompareOp : std::uint8_t {
        Never = 0, Less, Equal, LessEqual, Greater, NotEqual, GreaterEqual, Always
    };
    /// @enum BlendFactor @brief Defines a source or destination blend factor.
    enum class BlendFactor : std::uint8_t {
        Zero = 0, One, SrcColor, OneMinusSrcColor, SrcAlpha, OneMinusSrcAlpha,
        DstColor, OneMinusDstColor, DstAlpha, OneMinusDstAlpha,
    };
    /// @enum BlendOp @brief Defines how source and destination blend values are combined.
    enum class BlendOp : std::uint8_t { Add = 0, Subtract, ReverseSubtract, Min, Max };

    /**
     * @enum ShaderStage
     * @brief Identifies shader stages as individual flags or combinations.
     */
    enum class ShaderStage : std::uint32_t {
        /// @brief No shader stage.
        None = 0,
        /// @brief Vertex shader stage.
        Vertex = 1u << 0,
        /// @brief Fragment shader stage.
        Fragment = 1u << 1,
        /// @brief Compute shader stage.
        Compute = 1u << 2,
        /// @brief Geometry shader stage.
        Geometry = 1u << 3,
        /// @brief Tessellation control shader stage.
        TessCtrl = 1u << 4,
        /// @brief Tessellation evaluation shader stage.
        TessEval = 1u << 5,
    };

    /**
     * @brief Combines two shader stage values.
     * @param a First stage value.
     * @param b Second stage value.
     * @return A value containing both stage flags.
     */
    constexpr ShaderStage operator|(ShaderStage a, ShaderStage b) noexcept {
        return static_cast<ShaderStage>(static_cast<std::uint32_t>(a) | static_cast<std::uint32_t>(b));
    }

    /**
     * @brief Checks whether a shader stage value contains a flag.
     * @param value Stage value to inspect.
     * @param flag Flag to check.
     * @return True when the flag is present.
     */
    constexpr bool HasFlag(ShaderStage value, ShaderStage flag) noexcept {
        return (static_cast<std::uint32_t>(value) & static_cast<std::uint32_t>(flag)) != 0;
    }

    /// @enum IndexType @brief Defines the integer width of index data.
    enum class IndexType : std::uint8_t { UInt16 = 0, UInt32 };

    /** @} */

} // namespace pintor::renderer
