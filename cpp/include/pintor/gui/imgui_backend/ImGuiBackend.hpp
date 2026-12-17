/**
 * @file ImGuiBackend.hpp
 * @brief Stub Dear ImGui implementation of IGuiBackend.
 * @details This implementation establishes the GUI backend boundary without
 * linking against the real Dear ImGui sources. It produces empty draw data so
 * the GUI renderer binding and smoke tests can exercise the architecture
 * end to end without a native ImGui context.
 */

#pragma once

#include "pintor/gui/GuiBackend.hpp"

namespace pintor::gui::imgui_backend {

/**
 * @class ImGuiBackend
 * @brief Stub implementation of IGuiBackend for Dear ImGui.
 * @details The current implementation does not import platform input into a
 * native ImGui context, generate GUI draw commands, register textures, or
 * provide a native context. GetDrawData() returns an empty GuiDrawData until
 * Dear ImGui integration is implemented.
 */
class ImGuiBackend final : public IGuiBackend {
public:
    /// @brief Constructs an empty Dear ImGui GUI backend.
    ImGuiBackend();

    /// @brief Destroys the Dear ImGui GUI backend.
    ~ImGuiBackend() override;

    /**
     * @brief Returns the Dear ImGui backend kind.
     * @return GuiBackendKind::ImGui.
     */
    GuiBackendKind GetBackendKind() const noexcept override;

    /**
     * @brief Accepts a frame input snapshot.
     * @param input Platform-independent input for the frame.
     * @details The stub implementation currently does not forward input to
     * Dear ImGui.
     */
    void NewFrame(const GuiFrameInput& input) override;

    /**
     * @brief Finalizes the current stub GUI frame.
     * @details The stub implementation leaves the draw data empty.
     */
    void Render() override;

    /**
     * @brief Returns the empty draw data for the stub backend.
     * @return An empty GuiDrawData owned by this backend.
     */
    const GuiDrawData& GetDrawData() const noexcept override;

    /**
     * @brief Accepts an opaque texture identifier.
     * @param id Identifier to register.
     * @details The stub implementation currently does not retain registrations.
     */
    void RegisterTexture(GuiTextureId id) override;

    /**
     * @brief Accepts an opaque texture identifier for unregistration.
     * @param id Identifier to unregister.
     * @details The stub implementation currently has no registration state.
     */
    void UnregisterTexture(GuiTextureId id) override;

    /**
     * @brief Returns the native Dear ImGui context.
     * @return Always null while the stub implementation is active.
     */
    void* GetNativeContext() const noexcept override;

private:
    /// @brief Empty draw data until a real Dear ImGui context is wired.
    GuiDrawData m_drawData;
};

/**
 * @brief Creates a stub Dear ImGui GUI backend.
 * @return An owning IGuiBackend pointer containing an ImGuiBackend.
 */
GuiBackendPtr CreateImGuiBackend();

} // namespace pintor::gui::imgui_backend
