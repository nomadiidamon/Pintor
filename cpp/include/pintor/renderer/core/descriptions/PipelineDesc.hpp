/**
 * @file PipelineDesc.hpp
 * @brief Vertex layout, pipeline state, and pipeline creation descriptors.
 */

#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "pintor/renderer/core/types/Formats.hpp"
#include "pintor/renderer/core/types/Handles.hpp"
#include "pintor/renderer/core/types/PipelineState.hpp"

namespace pintor::renderer {

    /**
     * @defgroup PipelineDescriptors Pipeline descriptors
     * @brief Descriptions for vertex layouts and graphics or compute pipelines.
     * @ingroup ResourceDescriptors
     * @{
     */

    /**
     * @struct VertexAttributeDesc
     * @brief Describes one vertex input attribute.
     */
    struct VertexAttributeDesc {
        /// @brief Shader input location.
        std::uint32_t location = 0;
        /// @brief Vertex binding that supplies the attribute.
        std::uint32_t binding = 0;
        /// @brief Attribute data format.
        Format format = Format::RGB32_FLOAT;
        /// @brief Byte offset within a vertex.
        std::uint32_t offset = 0;
    };

    /**
     * @struct VertexBindingDesc
     * @brief Describes one vertex buffer binding.
     */
    struct VertexBindingDesc {
        /// @brief Vertex binding index.
        std::uint32_t binding = 0;
        /// @brief Byte distance between consecutive vertices or instances.
        std::uint32_t stride = 0;
        /// @brief Advances the binding once per instance instead of per vertex.
        bool perInstance = false;
    };

    /**
     * @struct VertexLayoutDesc
     * @brief Describes all vertex bindings and attributes.
     */
    struct VertexLayoutDesc {
        /// @brief Vertex buffer binding descriptions.
        std::vector<VertexBindingDesc> bindings;
        /// @brief Vertex attribute descriptions.
        std::vector<VertexAttributeDesc> attributes;
    };

    /**
     * @class VertexLayoutBuilder
     * @brief Builds a vertex binding layout and computes attribute offsets.
     * @details Attributes are added in input order. Each attribute advances the
     * binding's running byte offset by the size of its format.
     */
    class VertexLayoutBuilder {
    public:
        /**
         * @brief Constructs a builder for one vertex binding.
         * @param binding Vertex binding index.
         * @param perInstance Whether each entry advances once per instance.
         */
        explicit VertexLayoutBuilder(std::uint32_t binding, bool perInstance = false)
            : m_binding(binding), m_perInstance(perInstance) {}

        /**
         * @brief Appends an attribute and advances the running offset.
         * @param location Shader input location.
         * @param format Attribute data format.
         * @return This builder.
         */
        VertexLayoutBuilder& Add(std::uint32_t location, Format format) {
            VertexAttributeDesc attribute;
            attribute.location = location;
            attribute.binding = m_binding;
            attribute.format = format;
            attribute.offset = m_runningOffset;
            m_attributes.push_back(attribute);
            m_runningOffset += BytesPerTexel(format);
            return *this;
        }

        /**
         * @brief Appends this binding and its attributes to a layout.
         * @param layout Layout to update.
         */
        void AppendTo(VertexLayoutDesc& layout) const {
            VertexBindingDesc binding;
            binding.binding = m_binding;
            binding.stride = m_runningOffset;
            binding.perInstance = m_perInstance;
            layout.bindings.push_back(binding);
            layout.attributes.insert(layout.attributes.end(), m_attributes.begin(), m_attributes.end());
        }

        /**
         * @brief Builds a layout containing this binding.
         * @return A complete vertex layout for this binding.
         */
        VertexLayoutDesc Build() const {
            VertexLayoutDesc layout;
            AppendTo(layout);
            return layout;
        }

    private:
        std::uint32_t m_binding;
        bool m_perInstance;
        std::uint32_t m_runningOffset = 0;
        std::vector<VertexAttributeDesc> m_attributes;
    };

    /**
     * @struct RasterStateDesc
     * @brief Describes rasterization state.
     */
    struct RasterStateDesc {
        /// @brief Face culling mode.
        CullMode cullMode = CullMode::Back;
        /// @brief Winding direction of front-facing triangles.
        FrontFace frontFace = FrontFace::CounterClockwise;
        /// @brief Enables wireframe rasterization.
        bool wireframe = false;
        /// @brief Disables clipping of primitives outside the depth range.
        bool depthClampEnable = false;
    };

    /**
     * @struct DepthStencilStateDesc
     * @brief Describes depth and stencil testing state.
     */
    struct DepthStencilStateDesc {
        /// @brief Enables depth testing.
        bool depthTestEnable = true;
        /// @brief Enables writing depth results.
        bool depthWriteEnable = true;
        /// @brief Operation used to compare fragment and stored depth.
        CompareOp depthCompareOp = CompareOp::Less;
        /// @brief Enables stencil testing.
        bool stencilTestEnable = false;
    };

    /**
     * @struct ColorBlendAttachmentDesc
     * @brief Describes blending for one color attachment.
     */
    struct ColorBlendAttachmentDesc {
        /// @brief Enables blending for this attachment.
        bool blendEnable = false;
        /// @brief Blend factor applied to the source color.
        BlendFactor srcColorFactor = BlendFactor::SrcAlpha;
        /// @brief Blend factor applied to the destination color.
        BlendFactor dstColorFactor = BlendFactor::OneMinusSrcAlpha;
        /// @brief Operation used to combine source and destination color.
        BlendOp colorBlendOp = BlendOp::Add;
        /// @brief Blend factor applied to the source alpha.
        BlendFactor srcAlphaFactor = BlendFactor::One;
        /// @brief Blend factor applied to the destination alpha.
        BlendFactor dstAlphaFactor = BlendFactor::OneMinusSrcAlpha;
        /// @brief Operation used to combine source and destination alpha.
        BlendOp alphaBlendOp = BlendOp::Add;
    };

    /**
     * @enum BindingKind
     * @brief Identifies the resource kind represented by a binding slot.
     */
    enum class BindingKind : std::uint8_t {
        /// @brief A uniform buffer.
        UniformBuffer = 0,
        /// @brief A storage buffer.
        StorageBuffer,
        /// @brief A sampled texture.
        SampledTexture,
        /// @brief A sampler.
        Sampler,
        /// @brief A combined texture and sampler.
        CombinedTextureSampler,
        /// @brief A storage texture.
        StorageTexture,
    };

    /**
     * @struct BindingLayoutEntry
     * @brief Describes one resource binding slot.
     * @details The set and binding fields form a flat binding pair for both
     * direct backends and RHI binding layouts.
     */
    struct BindingLayoutEntry {
        /// @brief Descriptor set or binding-layout set index.
        std::uint32_t set = 0;
        /// @brief Binding index within the set.
        std::uint32_t binding = 0;
        /// @brief Kind of resource bound at this slot.
        BindingKind kind = BindingKind::UniformBuffer;
        /// @brief Shader stages that can access this binding.
        ShaderStage visibleStages = ShaderStage::Vertex | ShaderStage::Fragment;
        /// @brief Number of contiguous resources in an array binding.
        std::uint32_t arrayCount = 1;
    };

    /**
     * @struct BindingLayoutDesc
     * @brief Describes a complete resource binding layout.
     */
    struct BindingLayoutDesc {
        /// @brief Individual resource binding entries.
        std::vector<BindingLayoutEntry> entries;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /**
     * @struct GraphicsPipelineDesc
     * @brief Describes a graphics pipeline to create.
     */
    struct GraphicsPipelineDesc {
        /// @brief Handle of the vertex shader module.
        ShaderModuleHandle vertexShader;
        /// @brief Handle of the fragment shader module.
        ShaderModuleHandle fragmentShader;
        /// @brief Vertex input layout.
        VertexLayoutDesc vertexLayout;
        /// @brief Primitive assembly topology.
        PrimitiveTopology topology = PrimitiveTopology::TriangleList;
        /// @brief Rasterization state.
        RasterStateDesc rasterState;
        /// @brief Depth and stencil state.
        DepthStencilStateDesc depthStencilState;
        /// @brief Blend state for each color attachment.
        std::vector<ColorBlendAttachmentDesc> colorBlendAttachments;
        /// @brief Resource binding layout entries.
        std::vector<BindingLayoutEntry> bindingLayout;
        /// @brief Formats of the color attachments.
        std::vector<Format> colorAttachmentFormats;
        /// @brief Format of the depth attachment.
        Format depthAttachmentFormat = Format::Unknown;
        /// @brief MSAA sample count.
        std::uint32_t sampleCount = 1;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /**
     * @struct ComputePipelineDesc
     * @brief Describes a compute pipeline to create.
     */
    struct ComputePipelineDesc {
        /// @brief Handle of the compute shader module.
        ShaderModuleHandle computeShader;
        /// @brief Resource binding layout entries.
        std::vector<BindingLayoutEntry> bindingLayout;
        /// @brief Optional name used for debugging.
        std::string debugName;
    };

    /** @} */

} // namespace pintor::renderer
