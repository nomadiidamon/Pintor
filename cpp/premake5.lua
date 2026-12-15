-- Pintor Renderer — premake5.lua
--
-- Build toggles. Each backend is only compiled (and its
-- PINTOR_RENDERER_ENABLE_* macro only defined) when its flag below is true,
-- so an app that only wants OpenGL doesn't pull in Vulkan/NVRHI headers,
-- object code, or link requirements.
local ENABLE_OPENGL = true
local ENABLE_VULKAN = true
local ENABLE_NVRHI  = true
local ENABLE_IMGUI  = true

workspace "PintorRenderer"
    configurations { "Debug", "Release", "Dist" }
    platforms { "x64" }
    cppdialect "C++17"
    architecture "x86_64"
    startproject "pintor-renderer-tests"

    filter "configurations:Debug"
        defines { "PINTOR_RENDERER_DEBUG" }
        symbols "On"
        optimize "Off"

    filter "configurations:Release"
        defines { "PINTOR_RENDERER_RELEASE" }
        symbols "On"
        optimize "On"

    filter "configurations:Dist"
        defines { "PINTOR_RENDERER_DIST" }
        symbols "Off"
        optimize "Full"

    filter {}

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

group "Core"

project "pintor-renderer"
    kind "StaticLib"
    language "C++"
    location "build/pintor-renderer"
    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files {
        "include/pintor/renderer/**.hpp",
        "src/core/**.cpp",
        "src/core/**.hpp",
        "src/platform/**.cpp",
        "src/platform/**.hpp",
    }

    includedirs { "include" }

    if ENABLE_OPENGL then
        defines { "PINTOR_RENDERER_ENABLE_OPENGL" }
        files { "src/direct/gl/**.cpp", "src/direct/gl/**.hpp" }
    end

    if ENABLE_VULKAN then
        defines { "PINTOR_RENDERER_ENABLE_VULKAN" }
        files { "src/direct/vulkan/**.cpp", "src/direct/vulkan/**.hpp" }
    end

    if ENABLE_NVRHI then
        defines { "PINTOR_RENDERER_ENABLE_NVRHI" }
        files { "src/rhi/nvrhi_backend/**.cpp", "src/rhi/nvrhi_backend/**.hpp" }
    end

    if ENABLE_IMGUI then
        defines { "PINTOR_RENDERER_ENABLE_IMGUI" }
        files { "src/gui/**.cpp", "src/gui/**.hpp" }
    else
        files { "src/gui/GuiBackend.cpp", "src/gui/GuiRendererBinding.cpp" }
        removefiles { "src/gui/imgui_backend/**" }
    end

    filter "system:windows"
        systemversion "latest"
        defines { "PINTOR_RENDERER_PLATFORM_WINDOWS" }

    filter "system:linux"
        defines { "PINTOR_RENDERER_PLATFORM_LINUX" }

    filter "system:macosx"
        defines { "PINTOR_RENDERER_PLATFORM_MACOS" }

    filter {}

group "Tests"

project "pintor-renderer-tests"
    kind "ConsoleApp"
    language "C++"
    location "build/pintor-renderer-tests"
    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files { "tests/**.cpp", "tests/**.hpp" }
    includedirs { "include", "tests" }
    links { "pintor-renderer" }

    if ENABLE_OPENGL then defines { "PINTOR_RENDERER_ENABLE_OPENGL" } end
    if ENABLE_VULKAN then defines { "PINTOR_RENDERER_ENABLE_VULKAN" } end
    if ENABLE_NVRHI then defines { "PINTOR_RENDERER_ENABLE_NVRHI" } end
    if ENABLE_IMGUI then defines { "PINTOR_RENDERER_ENABLE_IMGUI" } end


group ""
