/**
 * @file WindowProvider.hpp
 * @brief Platform-neutral window-system interop boundary.
 * @details This API exposes opaque native window handles and dimensions without
 * depending on a renderer or any platform-specific graphics SDK.
 */

#pragma once

#include <cstdint>

namespace pintor::platform {

/**
 * @enum NativeWindowKind
 * @brief Identifies the native window-system handle format.
 */
enum class NativeWindowKind : std::uint8_t {
    /// @brief No recognized native window system.
    Unknown = 0,
    /// @brief Microsoft Windows Win32 API.
    Win32,
    /// @brief Xlib-based X11 window system.
    XlibX11,
    /// @brief Wayland display server.
    Wayland,
    /// @brief Apple Cocoa window system.
    Cocoa,
    /// @brief Android native window API.
    AndroidNativeWindow,
};

/**
 * @struct NativeWindowHandles
 * @brief Stores opaque handles for the native platform window.
 * @details Exactly which fields are populated is determined by kind. Callers
 * must not dereference or free any handle owned by the platform provider.
 */
struct NativeWindowHandles {
    /// @brief Identifies the native window-system and active handle fields.
    NativeWindowKind kind = NativeWindowKind::Unknown;

    /// @brief Win32 window handle (HWND).
    void* hwnd = nullptr;
    /// @brief Win32 application instance handle (HINSTANCE).
    void* hinstance = nullptr;

    /// @brief Xlib display connection (Display*).
    void* xlibDisplay = nullptr;
    /// @brief Xlib window ID (Window).
    std::uint64_t xlibWindow = 0;

    /// @brief Wayland display connection (wl_display*).
    void* waylandDisplay = nullptr;
    /// @brief Wayland window surface (wl_surface*).
    void* waylandSurface = nullptr;

    /// @brief Cocoa window view or window handle (NSWindow*).
    void* nsWindow = nullptr;
    /// @brief Android native window handle (ANativeWindow*).
    void* androidNativeWindow = nullptr;
};

/**
 * @struct WindowExtent
 * @brief Stores the current pixel dimensions of a window.
 */
struct WindowExtent {
    /// @brief Window width in pixels.
    std::uint32_t width = 0;
    /// @brief Window height in pixels.
    std::uint32_t height = 0;
};

/**
 * @class IWindowProvider
 * @brief Supplies native window handles and dimensions to subsystems.
 */
class IWindowProvider {
public:
    /// @brief Destroys the window provider.
    virtual ~IWindowProvider() = default;

    /**
     * @brief Returns the platform-native handles for the window.
     * @return Handles populated for the provider's native window kind.
     * @details Returned pointers refer to platform-owned objects whose lifetime
     * is managed by the provider.
     */
    virtual NativeWindowHandles GetNativeWindowHandles() const = 0;

    /**
     * @brief Returns the current drawable window extent.
     * @return Window width and height in pixels.
     * @details Values may change as the host window is resized.
     */
    virtual WindowExtent GetWindowExtent() const = 0;
};

} // namespace pintor::platform
