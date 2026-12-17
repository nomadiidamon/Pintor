/**
 * @file DeviceFactory.hpp
 * @brief Entry point for constructing renderer devices.
 * @details Keeping device creation in one factory means application code
 * depends on one header and one backend selection enum. Backends can be
 * added or removed from a build without changing renderer callers.
 */

#pragma once

#include "pintor/renderer/core/Span.hpp"
#include "pintor/renderer/core/RenderDevice.hpp" // also brings in DeviceCreateInfo
#include "pintor/renderer/core/Result.hpp"
#include "pintor/renderer/core/Types.hpp"

namespace pintor::renderer {

	/**
	 * @brief Constructs a renderer device for the requested backend.
	 * @param createInfo Device backend, surface, validation, and application settings.
	 * @return A render-device pointer on success, or an error on failure.
	 * @details Returns ErrorCode::UnsupportedBackend when the requested backend
	 * was not compiled into the build. See the PINTOR_RENDERER_ENABLE_* build
	 * options for backend selection.
	 */
	Result<RenderDevicePtr> CreateRenderDevice(const DeviceCreateInfo& createInfo);

	/**
	 * @brief Returns the backends compiled into this build.
	 * @return A non-owning span of available backend kinds.
	 * @details The span is suitable for UI or command-line backend pickers and
	 * for pre-flight checks before calling CreateRenderDevice().
	 * @warning The returned span references process-lifetime storage and must not
	 * be retained after the library is unloaded.
	 */
	Span<const BackendKind> GetAvailableBackends() noexcept;

} // namespace pintor::renderer
