/**
 * @file GuiRendererBinding.cpp
 * @brief Stub implementation of the GUI-to-renderer binding.
 * @details This implementation verifies that the GUI backend and renderer
 * device interfaces construct and connect correctly. Buffer uploads, pipeline
 * creation, and draw recording are not implemented; data-moving operations
 * return ErrorCode::UnsupportedFeature.
 */

#include "pintor/GuiRendererBinding.hpp"

namespace pintor {

namespace {
renderer::Error NotImplemented() {
    return renderer::Error(renderer::ErrorCode::UnsupportedFeature,
                           "GuiRendererBinding is a stub; this feature is not yet implemented.");
}
} // namespace

namespace {

class GuiRendererBindingImpl final : public IGuiRendererBinding {
public:
    GuiRendererBindingImpl(renderer::IRenderDevice& device, gui::IGuiBackend& guiBackend)
        : m_device(device), m_guiBackend(guiBackend) {}

    renderer::VoidResult UploadFontAtlas() override {
        return renderer::VoidResult(NotImplemented());
    }

    renderer::VoidResult RecordDrawData(const gui::GuiDrawData&,
                                        renderer::ICommandRecorder&) override {
        return renderer::VoidResult(NotImplemented());
    }

    renderer::Result<gui::GuiTextureId> RegisterRendererTexture(renderer::TextureHandle) override {
        return renderer::Result<gui::GuiTextureId>(NotImplemented());
    }

    void UnregisterRendererTexture(gui::GuiTextureId) override {}

private:
    renderer::IRenderDevice& m_device;
    gui::IGuiBackend& m_guiBackend;
};

} // namespace

renderer::Result<GuiRendererBindingPtr> CreateGuiRendererBinding(
    renderer::IRenderDevice& device, gui::IGuiBackend& guiBackend) {
    return renderer::Result<GuiRendererBindingPtr>(
        GuiRendererBindingPtr(new GuiRendererBindingImpl(device, guiBackend)));
}

} // namespace pintor
