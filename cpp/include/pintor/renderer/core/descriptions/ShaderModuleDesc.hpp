/**
 * @file ShaderModuleDesc.hpp
 * @brief Shader module creation descriptor.
 */

#pragma once

#include <cstddef>
#include <string>

#include "pintor/renderer/core/Span.hpp"
#include "pintor/renderer/core/types/PipelineState.hpp"

namespace pintor::renderer {

    /**
     * @defgroup ShaderDescriptors Shader descriptors
     * @brief Descriptions for shader modules.
     * @ingroup ResourceDescriptors
     * @{
     */

    /**
     * @struct ShaderModuleDesc
     * @brief Describes shader bytecode or source bytes to compile.
     * @details Interpretation is backend-specific. The interface layer does not
     * perform cross-compilation between backend shader formats.
     */
    struct ShaderModuleDesc {
        /// @brief Pipeline stage executed by this shader.
        ShaderStage stage = ShaderStage::Vertex;
        /// @brief Shader bytes or source data.
        Span<const std::byte> bytecode;
        /// @brief Name of the shader entry function.
        std::string entryPoint = "main";
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /** @} */

} // namespace pintor::renderer
