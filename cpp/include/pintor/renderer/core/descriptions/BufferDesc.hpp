/**
 * @file BufferDesc.hpp
 * @brief Buffer creation and initial data descriptors.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "pintor/renderer/core/Span.hpp"
#include "pintor/renderer/core/types/ResourceUsage.hpp"

namespace pintor::renderer {

    /**
     * @defgroup BufferDescriptors Buffer descriptors
     * @brief Descriptions for buffer creation and initial contents.
     * @ingroup ResourceDescriptors
     * @{
     */

    /**
     * @struct BufferDesc
     * @brief Describes a buffer to create.
     */
    struct BufferDesc {
        /// @brief Size of the buffer in bytes.
        std::uint64_t size = 0;
        /// @brief Operations for which the buffer may be used.
        BufferUsage usage = BufferUsage::None;
        /// @brief Preferred CPU and GPU memory access location.
        MemoryAccess memoryAccess = MemoryAccess::DeviceLocal;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /**
     * @struct BufferInitialData
     * @brief Supplies initial bytes for a newly created buffer.
     * @details Device implementations upload this data before returning the
     * resource handle, using an internal staging buffer when necessary.
     */
    struct BufferInitialData {
        /// @brief Initial bytes to upload.
        Span<const std::byte> data;
    };

    /** @} */

} // namespace pintor::renderer
