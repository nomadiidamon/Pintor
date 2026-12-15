/**
 * @file ResourceUsage.hpp
 * @brief Buffer and texture usage flags.
 * @details This file defines resource usage combinations and memory access
 * locations for buffers and textures.
 */

#pragma once

#include <cstdint>

namespace pintor::renderer {

    /**
     * @defgroup ResourceUsage Resource usage and memory access
     * @brief Flags describing how buffers and textures are used.
     * @{
     */

    /**
     * @enum BufferUsage
     * @brief Describes the intended uses of a buffer.
     */
    enum class BufferUsage : std::uint32_t {
        /// @brief The buffer is not used.
        None = 0,
        /// @brief The buffer supplies vertex input.
        VertexBuffer = 1u << 0,
        /// @brief The buffer supplies index data.
        IndexBuffer = 1u << 1,
        /// @brief The buffer supplies uniform data.
        UniformBuffer = 1u << 2,
        /// @brief The buffer is read or written as storage.
        StorageBuffer = 1u << 3,
        /// @brief The buffer supplies indirect draw or dispatch arguments.
        IndirectArgs = 1u << 4,
        /// @brief The buffer may be a transfer source.
        TransferSrc = 1u << 5,
        /// @brief The buffer may be a transfer destination.
        TransferDst = 1u << 6,
    };

    /**
     * @brief Combines two buffer usage values.
     * @param a First usage value.
     * @param b Second usage value.
     * @return A value containing both usage flags.
     */
    constexpr BufferUsage operator|(BufferUsage a, BufferUsage b) noexcept {
        return static_cast<BufferUsage>(static_cast<std::uint32_t>(a) | static_cast<std::uint32_t>(b));
    }

    /**
     * @brief Checks whether a buffer usage value contains a flag.
     * @param value Usage value to inspect.
     * @param flag Flag to check.
     * @return True when the flag is present.
     */
    constexpr bool HasFlag(BufferUsage value, BufferUsage flag) noexcept {
        return (static_cast<std::uint32_t>(value) & static_cast<std::uint32_t>(flag)) != 0;
    }

    /**
     * @enum TextureUsage
     * @brief Describes the intended uses of a texture.
     */
    enum class TextureUsage : std::uint32_t {
        /// @brief The texture is not used.
        None = 0,
        /// @brief The texture is sampled in a shader.
        Sampled = 1u << 0,
        /// @brief The texture is used as a render target.
        RenderTarget = 1u << 1,
        /// @brief The texture is used for depth or stencil.
        DepthStencil = 1u << 2,
        /// @brief The texture is read or written as storage.
        Storage = 1u << 3,
        /// @brief The texture may be a transfer source.
        TransferSrc = 1u << 4,
        /// @brief The texture may be a transfer destination.
        TransferDst = 1u << 5,
    };

    /**
     * @brief Combines two texture usage values.
     * @param a First usage value.
     * @param b Second usage value.
     * @return A value containing both usage flags.
     */
    constexpr TextureUsage operator|(TextureUsage a, TextureUsage b) noexcept {
        return static_cast<TextureUsage>(static_cast<std::uint32_t>(a) | static_cast<std::uint32_t>(b));
    }

    /**
     * @brief Checks whether a texture usage value contains a flag.
     * @param value Usage value to inspect.
     * @param flag Flag to check.
     * @return True when the flag is present.
     */
    constexpr bool HasFlag(TextureUsage value, TextureUsage flag) noexcept {
        return (static_cast<std::uint32_t>(value) & static_cast<std::uint32_t>(flag)) != 0;
    }

    /**
     * @enum MemoryAccess
     * @brief Describes the preferred CPU and GPU access location for resources.
     */
    enum class MemoryAccess : std::uint8_t {
        /// @brief Optimized for GPU access and may not permit CPU mapping.
        DeviceLocal = 0,
        /// @brief CPU-visible memory suitable for frequent CPU updates.
        HostVisible,
        /// @brief CPU-readable memory suitable for readback operations.
        HostReadback,
    };

    /** @} */

} // namespace pintor::renderer
