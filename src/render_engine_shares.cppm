//
// Created by Роман  Тимофеев on 29.04.2026.
//

module;
#include <vk_mem_alloc.h>
#include <re_typedefs.h>
#include <VkBootstrap.h>

#if defined(__APPLE__)
#include <mutex>
#include <vulkan/vulkan.hpp>
#endif

export module render_engine_shares;
#if defined(__linux__)
export import vulkan;
export import std;
#endif

export import cleanup_thread;

export struct AdditionalExtensions
{
    bool extended_color_space = false;
};

export vkb::Instance vkb_instance;
export vkb::PhysicalDevice vkb_physical_device;
export AdditionalExtensions enabled_additional_extensions = {};
export vk::SurfaceKHR vk_surface;

export vkb::Device vkb_device;
export std::recursive_mutex vkb_device_lock{};

export vk::Queue vk_queue;
export vkb::Swapchain vkb_swap_chain;

export std::unique_ptr<RenderEngine::CleanupThreadHandle> clean_thread = {};

export VmaAllocator vma_allocator;

export vk::CommandPool vk_transfer_command_pool;
export vk::CommandPool vk_render_command_pool;
export std::recursive_mutex vk_pool_lock{};

export vk::DescriptorSetLayout vk_empty_descriptor_set_layout;

export std::vector<vk::Image> vk_swap_chain_images;
export vk::SurfaceFormatKHR selected_swap_chain_format;
export bool selected_sc_gamma_corrected;
export std::vector<VkImageView> vk_swap_chain_views;
export std::vector<vk::Semaphore> vk_swap_chain_semaphores{};
export uint32_t next_image_semaphore = 0;

export vk::Format image_format_re_to_vk(RE_IMAGE_FORMATS formats);
export void init_swap_chain(bool recreate = false);
export void populate_swapchain();
export std::uint32_t rate_display_format(vk::Format format);
export std::uint32_t rate_color_space(vk::ColorSpaceKHR color_space);
