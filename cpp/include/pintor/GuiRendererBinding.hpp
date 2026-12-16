/**
 * @file GuiRendererBinding.hpp
 * @brief Optional adapter that connects GUI draw data to a renderer device.
 * @details IGuiRendererBinding is the only public type that depends on both a
 * GUI backend and a renderer device. Applications may instead consume
 * gui::GuiDrawData directly and record commands through
 * renderer::ICommandRecorder for full control.
 *
 * The adapter uploads the GUI font atlas, maintains texture-id mappings, and
 * converts each frame's GUI draw data into buffer uploads and draw calls.
 * It is constructed explicitly; IRenderDevice and IGuiBackend do not reach
 * back into it or into each other.
 */

#pragma once

#include "pintor/gui/GuiBackend.hpp"
#include "pintor/renderer/core/RenderDevice.hpp"
#include "pintor/renderer/core/CommandRecorder.hpp"

#include <memory>

namespace pintor {

/**
 * @class IGuiRendererBinding
 * @brief Converts GUI draw data into renderer commands and resource bindings.
 * @details The binding owns no lifetime dependency on the supplied renderer
 * device or GUI backend. Both references must remain valid for the binding's
 * lifetime.
 */
class IGuiRendererBinding {
public:
    /// @brief Destroys the GUI renderer binding.
    virtual ~IGuiRendererBinding() = default;

    /**
     * @brief Uploads the GUI font atlas and registers it with the GUI backend.
     * @return A successful result or a resource creation or upload error.
     * @pre Call once after construction and before the first RecordDrawData().
     * @details The binding creates a renderer texture and maps the GUI backend's
     * font-atlas texture identifier to that texture.
     */
    virtual renderer::VoidResult UploadFontAtlas() = 0;

    /**
     * @brief Records GUI draw data as renderer buffer uploads and draw calls.
     * @param drawData Current frame's platform-independent GUI draw data.
     * @param recorder Command recorder used for uploads and draw operations.
     * @return A successful result or a command, resource, or binding error.
     * @pre The caller must have an active render pass on recorder.
     * @details This operation is normally called once per frame. Vertex and
     * index data are uploaded or staged by the binding implementation.
     */
    virtual renderer::VoidResult RecordDrawData(const gui::GuiDrawData& drawData,
                                                renderer::ICommandRecorder& recorder) = 0;

    /**
     * @brief Registers an existing renderer texture with the GUI backend.
     * @param texture Renderer texture handle to expose to GUI draw commands.
     * @return A GUI texture identifier on success, or an error on failure.
     * @details This is used for in-GUI images or icons. The returned identifier
     * is passed by the GUI backend in GuiDrawCommand::textureId.
     */
    virtual renderer::Result<gui::GuiTextureId> RegisterRendererTexture(
        renderer::TextureHandle texture) = 0;

    /**
     * @brief Unregisters a GUI texture identifier.
     * @param id Identifier previously returned by RegisterRendererTexture().
     * @details The underlying renderer texture is not destroyed.
     */
    virtual void UnregisterRendererTexture(gui::GuiTextureId id) = 0;
};

/**
 * @brief Owning pointer used to retain a GUI renderer binding.
 */
using GuiRendererBindingPtr = std::unique_ptr<IGuiRendererBinding>;

/**
 * @brief Creates a GUI renderer binding.
 * @param device Renderer device used for resources and command recording.
 * @param guiBackend GUI backend used to obtain draw data and texture ids.
 * @return An owning binding pointer on success, or an error on failure.
 * @pre device and guiBackend must remain alive for the binding's lifetime.
 * @details The binding does not take ownership of either supplied reference.
 */
renderer::Result<GuiRendererBindingPtr> CreateGuiRendererBinding(
    renderer::IRenderDevice& device, gui::IGuiBackend& guiBackend);

} // namespace pintor
