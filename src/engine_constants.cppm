//
// Created by Onion on 24.11.2026.
//
module;
#ifdef __APPLE__
#include <vulkan/vulkan.hpp>
#endif

export module engine_constants;

#ifdef __linux__
import vulkan;
#endif

namespace RenderEngine
{
    export inline vk::ImageUsageFlags SWAPCHAIN_USAGE_FLAGS =
            vk::ImageUsageFlagBits::eStorage |
            vk::ImageUsageFlagBits::eColorAttachment |
            vk::ImageUsageFlagBits::eTransferDst;
    export inline vk::FormatFeatureFlags SWAPCHAIN_REQUIRED_FEATURES =
        vk::FormatFeatureFlagBits::eStorageImage |
        vk::FormatFeatureFlagBits::eColorAttachment |
        vk::FormatFeatureFlagBits::eTransferDst;

    export inline std::uint32_t DESIRED_SWAPCHAIN_WIDTH = 1920;
    export inline std::uint32_t DESIRED_SWAPCHAIN_HEIGHT = 1080;
}