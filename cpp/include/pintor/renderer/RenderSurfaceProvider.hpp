/**
 * @file RenderSurfaceProvider.hpp
 * @brief Renderer-specific interop with a host window.
 * @details Generic native window handles live in pintor/platform. This
 * interface adds graphics-context and presentation hooks needed by particular
 * renderer backends.
 */

#pragma once

#include "pintor/platform/WindowProvider.hpp"

namespace pintor::renderer {

/**
 * @class IRenderSurfaceProvider
 * @brief Provides platform window and backend-specific graphics surface hooks.
 * @details Implementations bridge the application windowing system to a
 * renderer backend. Backends should query only the optional hooks relevant to
 * their graphics API.
 */
class IRenderSurfaceProvider {
public:
    /// @brief Destroys the surface provider.
    virtual ~IRenderSurfaceProvider() = default;

    /**
     * @brief Returns the provider for the host native window.
     * @return A reference to the window provider owned by the host application.
     */
    virtual const pintor::platform::IWindowProvider& GetWindowProvider() const = 0;

    /**
     * @brief Returns the Metal rendering layer for the surface.
     * @return A pointer to a CAMetalLayer, or null when Metal surfaces are not
     * available.
     * @details Metal surface creation requires a CAMetalLayer in addition to
     * the platform native window handle.
     */
    virtual void* GetMetalLayer() const { return nullptr; }

    /**
     * @brief Checks whether OpenGL context management hooks are available.
     * @return True when MakeOpenGLContextCurrent() and SwapOpenGLBuffers()
     * are implemented and usable.
     */
    virtual bool SupportsOpenGLContext() const { return false; }

    /**
     * @brief Returns an OpenGL function-address loader.
     * @return Backend-specific loader state, or null when no loader is supplied.
     * @details The pointer type and lifetime are owned by the provider contract
     * and are interpreted by the selected OpenGL backend.
     */
    virtual void* GetOpenGLProcAddressLoader() const { return nullptr; }

    /// @brief Makes the host application's OpenGL context current.
    virtual void MakeOpenGLContextCurrent() {}

    /// @brief Presents the OpenGL frame to the host window.
    virtual void SwapOpenGLBuffers() {}
};

} // namespace pintor::renderer
