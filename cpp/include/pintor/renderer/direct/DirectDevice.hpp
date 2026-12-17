/**
 * @file DirectDevice.hpp
 * @brief Interfaces for direct-tier renderer devices and command recorders.
 * @details Direct backends expose native handles and surface lifecycle hooks
 * alongside the common device and command-recording interfaces.
 */

#pragma once

#include "pintor/renderer/core/RenderDevice.hpp"
#include "pintor/renderer/core/CommandRecorder.hpp"

namespace pintor::renderer::direct {

/**
 * @class IDirectDevice
 * @brief Device interface for direct graphics backends.
 * @details Portable code should prefer IRenderDevice and use this interface
 * when direct-tier capabilities such as surface resize notification are needed.
 */
class IDirectDevice : public IRenderDevice {
public:
    /**
     * @brief Returns the direct backend tier.
     * @return BackendTier::Direct.
     */
    BackendTier GetBackendTier() const noexcept final { return BackendTier::Direct; }

    /**
     * @brief Notifies the device that its rendering surface has been resized.
     * @param newSize New surface dimensions.
     * @details Windowing integration calls this for direct backends, which
     * manage their own swapchain or default-framebuffer sizing.
     */
    virtual void NotifySurfaceResized(Extent2D newSize) = 0;

    /**
     * @brief Returns the current swapchain or default-framebuffer backbuffer.
     * @return A texture handle usable as a render target for the current frame.
     * @warning The handle is valid only between BeginFrame() and EndFrame().
     */
    virtual TextureHandle GetCurrentBackbuffer() const noexcept = 0;
};

/**
 * @class IDirectCommandRecorder
 * @brief Command recorder interface for direct graphics backends.
 */
class IDirectCommandRecorder : public ICommandRecorder {
public:
    /**
     * @brief Returns the direct backend tier.
     * @return BackendTier::Direct.
     */
    BackendTier GetBackendTier() const noexcept final { return BackendTier::Direct; }
};

} // namespace pintor::renderer::direct
