/**
 * @file RHIDevice.hpp
 * @brief Interfaces for resource-tracking RHI devices and command recorders.
 * @details RHI backends use an underlying resource- and barrier-tracking
 * layer and expose native handles through the common interfaces.
 */

#pragma once

#include "pintor/renderer/core/RenderDevice.hpp"
#include "pintor/renderer/core/CommandRecorder.hpp"

namespace pintor::renderer::rhi {

/**
 * @class IRHIDevice
 * @brief Device interface for resource-tracking RHI backends.
 * @details Portable application code should prefer IRenderDevice.
 */
class IRHIDevice : public IRenderDevice {
public:
    /**
     * @brief Returns the RHI backend tier.
     * @return BackendTier::RHI.
     */
    BackendTier GetBackendTier() const noexcept final { return BackendTier::RHI; }

    /**
     * @brief Returns the current swapchain backbuffer.
     * @return A texture handle representing the current backbuffer.
     * @details This provides the same frame-loop access as
     * direct::IDirectDevice::GetCurrentBackbuffer().
     */
    virtual TextureHandle GetCurrentBackbuffer() const noexcept = 0;
};

/**
 * @class IRHICommandRecorder
 * @brief Command recorder interface for resource-tracking RHI backends.
 * @details InsertBarrier() may be a documented no-op when the RHI layer
 * automatically tracks resource state and inserts barriers. Portable code may
 * still call it; concrete backends must document their behavior.
 */
class IRHICommandRecorder : public ICommandRecorder {
public:
    /**
     * @brief Returns the RHI backend tier.
     * @return BackendTier::RHI.
     */
    BackendTier GetBackendTier() const noexcept final { return BackendTier::RHI; }
};

} // namespace pintor::renderer::rhi
