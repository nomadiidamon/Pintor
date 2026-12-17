/**
 * @file GuiBackend.hpp
 * @brief Renderer-independent GUI backend abstraction.
 * @details IGuiBackend converts platform input snapshots into tier-agnostic
 * vertices, indices, and opaque texture identifiers. It has no dependency on
 * IRenderDevice or ICommandRecorder and never allocates or accesses GPU
 * resources.
 *
 * Applications may pair a GUI backend with any renderer directly, or use
 * pintor::IGuiRendererBinding as an optional convenience adapter.
 */

#pragma once

#include <cstdint>
#include <memory>
#include <string_view>
#include <vector>

namespace pintor::gui {

/**
 * @enum GuiBackendKind
 * @brief Identifies a concrete GUI backend implementation.
 */
enum class GuiBackendKind : std::uint32_t {
    /// @brief No GUI backend has been selected.
    Unknown = 0,
    /// @brief Dear ImGui implementation.
    ImGui,
};

/**
 * @struct GuiFrameInput
 * @brief Platform-independent input snapshot for one GUI frame.
 * @details Applications map native platform events into this structure. An
 * ImGui implementation may alternatively accept input through its native IO
 * context and pass equivalent values to this abstraction.
 */
struct GuiFrameInput {
    /// @brief Seconds elapsed since the previous frame.
    float deltaTimeSeconds = 1.0f / 60.0f;
    /// @brief Width of the display or window in GUI coordinate units.
    float displayWidth = 0.0f;
    /// @brief Height of the display or window in GUI coordinate units.
    float displayHeight = 0.0f;
    /// @brief Horizontal mouse position in GUI coordinate units.
    float mouseX = 0.0f;
    /// @brief Vertical mouse position in GUI coordinate units.
    float mouseY = 0.0f;
    /// @brief Mouse-button states, indexed by button number.
    bool mouseDown[5] = {false, false, false, false, false};
    /// @brief Vertical mouse-wheel delta.
    float mouseWheel = 0.0f;
    /// @brief Horizontal mouse-wheel delta.
    float mouseWheelH = 0.0f;
};

/**
 * @struct GuiDrawVertex
 * @brief One GUI-space vertex containing position, texture coordinate, and color.
 * @details The layout follows the common immediate-mode GUI vertex shape
 * without depending on a concrete GUI library.
 */
struct GuiDrawVertex {
    /// @brief X and Y position in GUI coordinate units.
    float position[2];
    /// @brief U and V texture coordinates.
    float uv[2];
    /// @brief Packed RGBA8 color value.
    std::uint32_t color;
};

/**
 * @brief Opaque texture identifier interpreted only by a renderer binding.
 * @details The GUI backend never interprets this value or owns the associated
 * texture resource.
 * @see pintor::IGuiRendererBinding
 */
using GuiTextureId = std::uint64_t;

/**
 * @struct GuiDrawCommand
 * @brief One indexed draw command and its clipping rectangle.
 * @details Vertex and index offsets are relative to the containing GuiDrawList.
 */
struct GuiDrawCommand {
    /// @brief Offset of the first vertex in the draw list.
    std::uint32_t vertexOffset = 0;
    /// @brief Offset of the first index in the draw list.
    std::uint32_t indexOffset = 0;
    /// @brief Number of indices to draw.
    std::uint32_t indexCount = 0;
    /// @brief Opaque texture identifier used by this command.
    GuiTextureId textureId = 0;
    /// @brief Minimum X coordinate of the clipping rectangle.
    float clipRectMinX = 0.0f;
    /// @brief Minimum Y coordinate of the clipping rectangle.
    float clipRectMinY = 0.0f;
    /// @brief Maximum X coordinate of the clipping rectangle.
    float clipRectMaxX = 0.0f;
    /// @brief Maximum Y coordinate of the clipping rectangle.
    float clipRectMaxY = 0.0f;
};

/**
 * @struct GuiDrawList
 * @brief One list of GUI vertices, indices, and draw commands.
 * @details Draw command offsets are relative to this list's vertices and indices.
 */
struct GuiDrawList {
    /// @brief Vertices used by the draw commands in this list.
    std::vector<GuiDrawVertex> vertices;
    /// @brief 32-bit indices used by the draw commands in this list.
    std::vector<std::uint32_t> indices;
    /// @brief Draw commands grouped in this list.
    std::vector<GuiDrawCommand> commands;
};

/**
 * @struct GuiDrawData
 * @brief Complete tier-agnostic draw data produced for one GUI frame.
 * @details An IGuiRendererBinding consumes this data and converts it into
 * resource uploads and command-recorder operations. IGuiBackend never performs
 * renderer operations itself.
 */
struct GuiDrawData {
    /// @brief GUI draw lists generated for the frame.
    std::vector<GuiDrawList> drawLists;
    /// @brief X coordinate of the display origin.
    float displayPosX = 0.0f;
    /// @brief Y coordinate of the display origin.
    float displayPosY = 0.0f;
    /// @brief Width of the display area in GUI coordinates.
    float displaySizeX = 0.0f;
    /// @brief Height of the display area in GUI coordinates.
    float displaySizeY = 0.0f;
    /// @brief Horizontal scale from GUI coordinates to framebuffer pixels.
    float framebufferScaleX = 1.0f;
    /// @brief Vertical scale from GUI coordinates to framebuffer pixels.
    float framebufferScaleY = 1.0f;

    /**
     * @brief Checks whether the frame contains any GUI draw lists.
     * @return True if no draw lists are present.
     */
    bool IsEmpty() const noexcept { return drawLists.empty(); }
};

/**
 * @class IGuiBackend
 * @brief Interface for renderer-independent GUI implementations.
 * @details Implementations wrap a specific immediate-mode or retained-mode
 * GUI library. Public methods use only GUI input and draw-data types; no
 * renderer or command-recorder dependency is exposed.
 */
class IGuiBackend {
public:
    /// @brief Destroys the GUI backend.
    virtual ~IGuiBackend() = default;

    /**
     * @brief Returns the concrete GUI backend kind.
     * @return Selected GUI implementation.
     */
    virtual GuiBackendKind GetBackendKind() const noexcept = 0;

    /**
     * @brief Begins a new GUI frame using the latest input snapshot.
     * @param input Platform-independent mouse, wheel, and timing input.
     * @details After this call, widget or UI operations may be issued until
     * Render() is called.
     */
    virtual void NewFrame(const GuiFrameInput& input) = 0;

    /**
     * @brief Finalizes the current frame and generates draw data.
     * @details GetDrawData() may be called after this operation.
     */
    virtual void Render() = 0;

    /**
     * @brief Returns draw data produced by the latest Render().
     * @return Draw data owned by the GUI backend.
     */
    virtual const GuiDrawData& GetDrawData() const noexcept = 0;

    /**
     * @brief Registers an application-provided opaque GUI texture identifier.
     * @param id Identifier associated with an externally owned renderer texture.
     * @details The backend does not allocate or own any GPU resource. Applications
     * may use pintor::IGuiRendererBinding::RegisterRendererTexture() instead,
     * which manages the mapping to a renderer texture handle.
     */
    virtual void RegisterTexture(GuiTextureId id) = 0;

    /**
     * @brief Unregisters an opaque GUI texture identifier.
     * @param id Identifier previously passed to RegisterTexture().
     * @details This operation does not destroy the externally owned texture.
     */
    virtual void UnregisterTexture(GuiTextureId id) = 0;

    /**
     * @brief Returns the concrete GUI library's native context.
     * @return An opaque native context pointer, or null if unsupported.
     * @details The pointer interpretation depends on GetBackendKind().
     * @warning Using this handle couples application code to a concrete GUI
     * library implementation.
     */
    virtual void* GetNativeContext() const noexcept = 0;
};

/**
 * @brief Owning pointer used to retain a GUI backend.
 */
using GuiBackendPtr = std::unique_ptr<IGuiBackend>;

/**
 * @brief Creates a GUI backend implementation.
 * @param kind GUI backend implementation to construct.
 * @return An owning GUI backend pointer, or null if unsupported.
 * @details The factory mirrors the dispatch pattern of DeviceFactory.hpp.
 */
GuiBackendPtr CreateGuiBackend(GuiBackendKind kind);

} // namespace pintor::gui
