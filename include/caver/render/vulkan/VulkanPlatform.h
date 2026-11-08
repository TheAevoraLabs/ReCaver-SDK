// Vulkan platform selection (CaverVulkan). Credit: Quantum Creeper /
// Aevora Labs.
//
// The platform surface PFN types (PFN_vkCreateAndroidSurfaceKHR,
// PFN_vkCreateXcbSurfaceKHR, PFN_vkCreateWaylandSurfaceKHR, ...) and
// extension-name macros live in the platform headers, which vulkan.h
// includes only when the matching VK_USE_PLATFORM_* macro is defined.
// Include this header BEFORE any <vulkan/vulkan.h> (or vk_mem_alloc.h,
// which includes it) in every Vulkan TU, so the defines are set exactly
// once and identically everywhere.
#ifndef CAVER_RENDER_VULKANPLATFORM_H
#define CAVER_RENDER_VULKANPLATFORM_H

#if defined(__ANDROID__)
#define VK_USE_PLATFORM_ANDROID_KHR
#elif defined(_WIN32)
#define VK_USE_PLATFORM_WIN32_KHR
#elif defined(__linux__)
#define VK_USE_PLATFORM_XCB_KHR
#define VK_USE_PLATFORM_WAYLAND_KHR
#endif

#endif // CAVER_RENDER_VULKANPLATFORM_H
