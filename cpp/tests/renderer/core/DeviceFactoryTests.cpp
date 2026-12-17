#include <pintor/renderer/core/DeviceFactory.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <string>

namespace pintor::renderer {
	namespace {

		bool ContainsBackend(Span<const BackendKind> backends, BackendKind kind) {
			return std::find(backends.begin(), backends.end(), kind) != backends.end();
		}

		TEST(DeviceFactoryTests, ReportsOnlyEnabledBackends) {
			const Span<const BackendKind> backends = GetAvailableBackends();

#if defined(PINTOR_RENDERER_ENABLE_OPENGL)
			EXPECT_TRUE(ContainsBackend(backends, BackendKind::OpenGL));
#else
			EXPECT_FALSE(ContainsBackend(backends, BackendKind::OpenGL));
#endif

#if defined(PINTOR_RENDERER_ENABLE_VULKAN)
			EXPECT_TRUE(ContainsBackend(backends, BackendKind::Vulkan));
#else
			EXPECT_FALSE(ContainsBackend(backends, BackendKind::Vulkan));
#endif

#if defined(PINTOR_RENDERER_ENABLE_NVRHI)
			EXPECT_TRUE(ContainsBackend(backends, BackendKind::NVRHI));
#else
			EXPECT_FALSE(ContainsBackend(backends, BackendKind::NVRHI));
#endif
		}

		TEST(DeviceFactoryTests, AvailableBackendsReturnStableStorage) {
			const Span<const BackendKind> first = GetAvailableBackends();
			const Span<const BackendKind> second = GetAvailableBackends();

			EXPECT_EQ(first.data(), second.data());
			EXPECT_EQ(first.size(), second.size());
		}

#if defined(PINTOR_RENDERER_ENABLE_OPENGL)
		TEST(DeviceFactoryTests, CreatesEnabledOpenGLDevice) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::OpenGL;
			createInfo.applicationName = "DeviceFactoryTest";

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			ASSERT_TRUE(result.IsOk());
			ASSERT_NE(result.Value(), nullptr);
			EXPECT_EQ(result.Value()->GetBackendKind(), BackendKind::OpenGL);
			EXPECT_EQ(result.Value()->GetBackendTier(), BackendTier::Direct);
		}
#else
		TEST(DeviceFactoryTests, RejectsDisabledOpenGLBackend) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::OpenGL;

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			EXPECT_TRUE(result.IsError());
			EXPECT_EQ(result.Err().code, ErrorCode::UnsupportedBackend);
		}
#endif

#if defined(PINTOR_RENDERER_ENABLE_VULKAN)
		TEST(DeviceFactoryTests, CreatesEnabledVulkanDevice) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::Vulkan;

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			ASSERT_TRUE(result.IsOk());
			ASSERT_NE(result.Value(), nullptr);
			EXPECT_EQ(result.Value()->GetBackendKind(), BackendKind::Vulkan);
			EXPECT_EQ(result.Value()->GetBackendTier(), BackendTier::Direct);
		}
#else
		TEST(DeviceFactoryTests, RejectsDisabledVulkanBackend) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::Vulkan;

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			EXPECT_TRUE(result.IsError());
			EXPECT_EQ(result.Err().code, ErrorCode::UnsupportedBackend);
		}
#endif

#if defined(PINTOR_RENDERER_ENABLE_NVRHI)
		TEST(DeviceFactoryTests, CreatesEnabledNVRHIDevice) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::NVRHI;

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			ASSERT_TRUE(result.IsOk());
			ASSERT_NE(result.Value(), nullptr);
			EXPECT_EQ(result.Value()->GetBackendKind(), BackendKind::NVRHI);
			EXPECT_EQ(result.Value()->GetBackendTier(), BackendTier::RHI);
		}
#else
		TEST(DeviceFactoryTests, RejectsDisabledNVRHIBackend) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::NVRHI;

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			EXPECT_TRUE(result.IsError());
			EXPECT_EQ(result.Err().code, ErrorCode::UnsupportedBackend);
		}
#endif

		TEST(DeviceFactoryTests, RejectsUnknownBackend) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::Unknown;

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			EXPECT_TRUE(result.IsError());
			EXPECT_EQ(result.Err().code, ErrorCode::UnsupportedBackend);
			EXPECT_NE(result.Err().message.find("Unknown"), std::string::npos);
		}

		TEST(DeviceFactoryTests, RejectsKnownBackendNotImplementedByFactory) {
			DeviceCreateInfo createInfo;
			createInfo.backend = BackendKind::D3D12;

			Result<RenderDevicePtr> result = CreateRenderDevice(createInfo);

			EXPECT_TRUE(result.IsError());
			EXPECT_EQ(result.Err().code, ErrorCode::UnsupportedBackend);
			EXPECT_NE(result.Err().message.find("D3D12"), std::string::npos);
		}

	} // namespace
} // namespace pintor::renderer
