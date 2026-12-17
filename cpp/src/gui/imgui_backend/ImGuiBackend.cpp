/**
 * @file ImGuiBackend.cpp
 * @brief Implements the stub Dear ImGui backend.
 * @details The implementation does not yet interact with Dear ImGui. It
 * returns empty draw data and null for the native context.
 */

#include "pintor/gui/imgui_backend/ImGuiBackend.hpp"

namespace pintor::gui::imgui_backend {

	ImGuiBackend::ImGuiBackend() = default;
	ImGuiBackend::~ImGuiBackend() = default;

	GuiBackendKind ImGuiBackend::GetBackendKind() const noexcept { return GuiBackendKind::ImGui; }

	void ImGuiBackend::NewFrame(const GuiFrameInput&) {
		/** @brief Input forwarding is not implemented in the stub backend. */
	}

	void ImGuiBackend::Render() {
		/** @brief The stub represents a valid empty GUI frame. */
		m_drawData = GuiDrawData{};
	}

	const GuiDrawData& ImGuiBackend::GetDrawData() const noexcept { return m_drawData; }

	void ImGuiBackend::RegisterTexture(GuiTextureId) {}
	void ImGuiBackend::UnregisterTexture(GuiTextureId) {}

	void* ImGuiBackend::GetNativeContext() const noexcept { return nullptr; }

	GuiBackendPtr CreateImGuiBackend() {
		return std::make_unique<ImGuiBackend>();
	}

} // namespace pintor::gui::imgui_backend
