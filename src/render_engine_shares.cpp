//
// Created by Onion on 13.08.2026.
//
module;

#include <VkBootstrap.h>

#include <re_typedefs.h>

#ifdef __APPLE__
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_format_traits.hpp>
#endif

module render_engine_shares;
import engine_constants;

#ifdef __linux__
import vulkan;
import std;
#endif

vk::Format image_format_re_to_vk(RE_IMAGE_FORMATS formats) {
    switch (formats) {
        case RE_IMAGE_FORMAT_R8:
            return vk::Format::eR8Srgb;
        case RE_IMAGE_FORMAT_RGB8:
            return vk::Format::eR8G8B8Srgb;
        case RE_IMAGE_FORMAT_BGR8:
            return vk::Format::eB8G8R8Srgb;
        case RE_IMAGE_FORMAT_RGBA8:
            return vk::Format::eR8G8B8A8Srgb;
        case RE_IMAGE_FORMAT_DEPTH:
            return vk::Format::eD32Sfloat;
        case RE_IMAGE_FORMAT_FLOAT4:
            return vk::Format::eR32G32B32A32Sfloat;
    }

    return vk::Format::eR8G8B8A8Srgb;
}


std::uint32_t rate_display_format(vk::Format format)
{
    if (vk::componentCount(format) != 4)
    {
        return 0;
    }

    return  vk::componentBits(format, 0);
}

std::uint32_t rate_color_space(vk::ColorSpaceKHR color_space)
{
    switch (color_space)
    {
    case vk::ColorSpaceKHR::eExtendedSrgbLinearEXT:
        return 1;
    case vk::ColorSpaceKHR::eHdr10St2084EXT:
    case vk::ColorSpaceKHR::eHdr10HlgEXT:
        return 10;
    }

    return 0;
}

void init_swap_chain(bool recreate) {

    auto swap_chain_builder = vkb::SwapchainBuilder(
        vkb_device,
        vk_surface
    ).set_desired_format(selected_swap_chain_format);

    swap_chain_builder.add_image_usage_flags(
        static_cast<VkImageUsageFlags>(RenderEngine::SWAPCHAIN_USAGE_FLAGS)
    );

    if (recreate) {
        swap_chain_builder.set_old_swapchain(vkb_swap_chain);
        vkb_swap_chain.destroy_image_views(vk_swap_chain_views);
    }

    vk::PhysicalDevice device = vkb_physical_device.physical_device;
    vk::SurfaceCapabilitiesKHR surface_caps = device.getSurfaceCapabilitiesKHR(vk_surface);

    std::uint32_t clamped_width = std::min(surface_caps.maxImageExtent.width, 3840U);
    std::uint32_t clamped_height = std::min(surface_caps.maxImageExtent.height, 2048U);

    std::uint32_t rec_width = std::min(
        clamped_width, std::max(RenderEngine::DESIRED_SWAPCHAIN_WIDTH, surface_caps.minImageExtent.width)
    );

    std::uint32_t rec_height = std::min(
    clamped_height, std::max(RenderEngine::DESIRED_SWAPCHAIN_HEIGHT, surface_caps.minImageExtent.height)
    );

    swap_chain_builder.set_desired_extent(
        rec_width,
        rec_height);

    auto swap_chain = swap_chain_builder.build();

    if (!swap_chain.has_value()) {
        throw std::runtime_error(std::format("Failed to build swap chain: {}", swap_chain.error().message()));
    }

    vkb::destroy_swapchain(vkb_swap_chain);

    vkb_swap_chain = swap_chain.value();
}

void populate_swapchain() {
    auto images = vkb_swap_chain.get_images().value();
    auto image_views = vkb_swap_chain.get_image_views().value();
    vk_swap_chain_images.clear();
    vk_swap_chain_views.clear();

    vk_swap_chain_semaphores.reserve(vkb_swap_chain.image_count);


    vk::Device _device = vkb_device.device;

    for (auto semaphore: vk_swap_chain_semaphores) {
        vkb_device_lock.lock();
        _device.destroy(semaphore);
        vkb_device_lock.unlock();
    }

    vk_swap_chain_semaphores.clear();

    vk::SemaphoreCreateInfo sci{};

    for (size_t i = 0; i < vkb_swap_chain.image_count; i++) {
        vkb_device_lock.lock();
        vk_swap_chain_semaphores.emplace_back(_device.createSemaphore(sci));
        vkb_device_lock.unlock();
    }


    vk_swap_chain_images.reserve(images.size());
    vk_swap_chain_views.reserve(images.size());

    for (uint32_t i = 0; i < images.size(); i++) {
        vk_swap_chain_images.emplace_back(images[i]);
        vk_swap_chain_views.emplace_back(image_views[i]);
    }
}
