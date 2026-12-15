/**
 * @file Backend.hpp
 * @brief Graphics backend identity types.
 * @details This file describes the concrete graphics backend and whether it
 * directly manages graphics state or uses a higher-level rendering interface.
 */

#pragma once

#include <cstdint>
#include <string_view>

namespace pintor::renderer {

    /**
     * @defgroup BackendIdentity Backend identity
     * @brief Backend kinds and implementation tiers.
     * @details These values describe a renderer implementation for capability
     * queries, logging, and native handle access.
     * @{
     */

    /**
     * @enum BackendKind
     * @brief Identifies the concrete graphics backend.
     */
    enum class BackendKind : std::uint8_t {
        /// @brief No backend has been selected.
        Unknown = 0,
        /// @brief OpenGL backend.
        OpenGL,
        /// @brief Vulkan backend.
        Vulkan,
        /// @brief Direct3D 12 backend.
        D3D12,
        /// @brief Metal backend.
        Metal,
        /// @brief NVRHI abstraction backend.
        NVRHI,
    };

    /**
     * @enum BackendTier
     * @brief Identifies whether the backend manages graphics state.
     * @details Direct backends require the application to manage synchronization
     * and resource barriers. RHI backends track state automatically.
     */
    enum class BackendTier : std::uint8_t {
        /// @brief The application manages synchronization and barriers.
        Direct = 0,
        /// @brief The backend abstraction manages synchronization and barriers.
        RHI = 1,
    };

    /**
     * @brief Converts a backend kind to a readable name.
     * @param kind Backend kind to convert.
     * @return The name of the backend kind.
     */
    std::string_view ToString(BackendKind kind) noexcept;

    /**
     * @brief Converts a backend tier to a readable name.
     * @param tier Backend tier to convert.
     * @return The name of the backend tier.
     */
    std::string_view ToString(BackendTier tier) noexcept;

    /** @} */

} // namespace pintor::renderer
