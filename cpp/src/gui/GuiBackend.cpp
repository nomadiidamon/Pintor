/**
 * @file GuiBackend.cpp
 * @brief Dispatches GUI backend creation to the selected implementation.
 * @details CreateGuiBackend() forwards supported backend kinds to their
 * implementation-specific factory, following the renderer device factory
 * dispatch pattern.
 */

#include "pintor/gui/GuiBackend.hpp"
#include "pintor/gui/imgui_backend/ImGuiBackend.hpp"

namespace pintor::gui {

	GuiBackendPtr CreateGuiBackend(GuiBackendKind kind) {
		switch (kind) {
		case GuiBackendKind::ImGui:
			return imgui_backend::CreateImGuiBackend();
		case GuiBackendKind::Unknown:
		default:
			return nullptr;
		}
	}

} // namespace pintor::gui
