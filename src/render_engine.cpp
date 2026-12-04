//
// Created by Роман  Тимофеев on 27.04.2026.
//
module;
#include <VkBootstrap.h>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vk_mem_alloc.h>
#include "uid.h"
#include <re_typedefs.h>

#include <memory>

#include "export_macro.h"


#if defined(__APPLE__)
#include <iostream>
#include <format>
#include <print>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#endif

module render_engine;

#if defined(__linux__)
import std;
import vulkan;
#endif
import command_encoders;
import synchronization;
import render_engine_shares;
import Image;
import engine_constants;

inline void init_command_pool() {
    auto device = vk::Device(vkb_device.device);

    auto command_pool_create_info = vk::CommandPoolCreateInfo{
    };

    command_pool_create_info.queueFamilyIndex = vkb_device.get_queue_index(vkb::QueueType::graphics).value();
    command_pool_create_info.flags = vk::CommandPoolCreateFlagBits::eTransient;

    auto command_pool = device.createCommandPool(
        command_pool_create_info
    );

    vk_transfer_command_pool = command_pool;

    command_pool_create_info.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer;

    command_pool = device.createCommandPool(
        command_pool_create_info
    );

    vk_render_command_pool = command_pool;
}

bool RenderEngine::gamma_correction_required()
{
    return selected_sc_gamma_corrected;
}

void RenderEngine::init(
    GLFWwindow *window
) {
    uint32_t glfw_extension_count;
    const char **glfw_extensions = glfwGetRequiredInstanceExtensions(&glfw_extension_count);

    auto instance_builder =
            vkb::InstanceBuilder()
            .set_app_name("Render Engine")
            .set_minimum_instance_version(1, 4)
            .enable_extensions(glfw_extension_count, glfw_extensions)
            .enable_validation_layers();

    vkb::SystemInfo system_info = vkb::SystemInfo::get_system_info().value();

    if (system_info.is_extension_available(VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME))
    {
        enabled_additional_extensions.extended_color_space = true;
        instance_builder.enable_extension(VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME);
    }

    auto instance_building_result = instance_builder.build();

    if (!instance_building_result.has_value()) {
        throw std::runtime_error(std::format(
            "failed to create instance: {}",
            instance_building_result.error().message()
        ));
    }

    vkb_instance = instance_building_result.value();

    VkSurfaceKHR surface;

    auto result = glfwCreateWindowSurface(
        vkb_instance.instance,
        window,
        nullptr,
        &surface
    );

    if (result != VK_SUCCESS) {
        const char* err_text;
        glfwGetError(&err_text);
        throw std::runtime_error(std::format("Failed to create surface {}", err_text));
    }

    vk_surface = vk::SurfaceKHR(surface);

    auto features = VkPhysicalDeviceFeatures{};
    features.shaderInt64 = true;
    //auto features1_1 = VkPhysicalDeviceVulkan11Features{};

    auto features1_2 = VkPhysicalDeviceVulkan12Features{};
    features1_2.timelineSemaphore = true;
    features1_2.bufferDeviceAddress = true;

    auto features1_3 = VkPhysicalDeviceVulkan13Features{};
    features1_3.dynamicRendering = true;
    features1_3.synchronization2 = true;

    auto features1_4= VkPhysicalDeviceVulkan14Features{};
    features1_4.dynamicRenderingLocalRead = true;

    auto device_derivatives_features = VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR{};
    device_derivatives_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_FEATURES_KHR;
    device_derivatives_features.computeDerivativeGroupQuads = true;

    auto physical_device_selector = vkb::PhysicalDeviceSelector(
                vkb_instance, vk_surface)
            .add_required_extensions({
                VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
                VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME,
                VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME,
                VK_KHR_MULTIVIEW_EXTENSION_NAME,
                VK_KHR_MAINTENANCE2_EXTENSION_NAME,
                VK_KHR_GET_MEMORY_REQUIREMENTS_2_EXTENSION_NAME,
                VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME,
                VK_KHR_DYNAMIC_RENDERING_LOCAL_READ_EXTENSION_NAME
            })
#ifndef __APPLE__
            .add_required_extension(VK_KHR_COMPUTE_SHADER_DERIVATIVES_EXTENSION_NAME)
            .add_required_extension_features(device_derivatives_features)
#endif
            .set_required_features(features)
            .set_required_features_12(features1_2)
            .set_required_features_13(features1_3)
            .set_required_features_14(features1_4);

    auto selected_physical_device = physical_device_selector.select();

    if (!selected_physical_device.has_value())
    {
        throw std::runtime_error(std::format(
            "Failed to select physical device: {}",
            selected_physical_device.error().message()));
    }

    vkb_physical_device = selected_physical_device.value();

    std::println("Found GPU: {}", vkb_physical_device.name);

    auto device = vkb::DeviceBuilder(
        vkb_physical_device
    ).build();

    if (!device.has_value()) {
        throw std::runtime_error(std::format(
            "Failed to build device: {}",
            device.error().message()
        ));
    }

    vkb_device = device.value();

    vk::Device vk_device = vkb_device.device;
    VkQueue queue = vkb_device.get_queue(vkb::QueueType::graphics).value();

    vk_queue = vk::Queue(queue);
    vk::PhysicalDevice physical_device = vkb_physical_device.physical_device;

    std::vector<vk::SurfaceFormatKHR> available_surface_formats = physical_device.getSurfaceFormatsKHR(
        surface
    );

    //Searchin for display format with required usage, also rate them according to subjective BEST format declaration
    vk::SurfaceFormatKHR selected_sc_format;
    std::uint32_t selected_sc_rating = 0;
    bool some_sc_format_selected = false;

    for (auto& potential_format : available_surface_formats)
    {
        vk::FormatProperties potential_format_properties =
            physical_device.getFormatProperties(potential_format.format);

        if ((potential_format_properties.optimalTilingFeatures & SWAPCHAIN_REQUIRED_FEATURES) ==
            SWAPCHAIN_REQUIRED_FEATURES
            )
        {
            std::uint32_t _rating =
                rate_color_space(potential_format.colorSpace) +
                rate_display_format(potential_format.format);
            if (_rating > selected_sc_rating || !some_sc_format_selected)
            {
                selected_sc_rating = _rating;
                selected_sc_format = potential_format;
            }

            some_sc_format_selected = true;
        }
    }

    if (!some_sc_format_selected)
    {
        std::println("Failed to find any suitable format");
        throw std::runtime_error("No suitable swap-chain format");
    }

    selected_swap_chain_format = selected_sc_format;

    std::println(
        "Selected swap-chain format: {}\nWith color space: {}",
        to_string(selected_swap_chain_format.format),
        to_string(selected_swap_chain_format.colorSpace)
    );

    //Set flag if renderer should gamma correct
    selected_sc_gamma_corrected = to_string(selected_sc_format.format).contains("Srgb") || to_string(selected_sc_format.colorSpace).contains("Nonlinear");

    init_swap_chain();
    populate_swapchain();
    init_command_pool();

    VmaVulkanFunctions vulkan_functions = {};
    vulkan_functions.vkGetInstanceProcAddr = vkGetInstanceProcAddr;
    vulkan_functions.vkGetDeviceProcAddr = vkGetDeviceProcAddr;
    vulkan_functions.vkGetBufferMemoryRequirements2KHR =
            reinterpret_cast<PFN_vkGetBufferMemoryRequirements2KHR>(vkGetInstanceProcAddr(
                vkb_instance.instance, "vkGetBufferMemoryRequirements2KHR"));
    vulkan_functions.vkGetImageMemoryRequirements2KHR =
            reinterpret_cast<PFN_vkGetImageMemoryRequirements2KHR>(vkGetInstanceProcAddr(
                vkb_instance.instance, "vkGetImageMemoryRequirements2KHR"));

    VmaAllocatorCreateInfo vma_allocator_create_info = {};
    vma_allocator_create_info.vulkanApiVersion = VK_API_VERSION_1_4;
    vma_allocator_create_info.physicalDevice = vkb_physical_device.physical_device;
    vma_allocator_create_info.device = vkb_device.device;
    vma_allocator_create_info.instance = vkb_instance.instance;
    vma_allocator_create_info.pVulkanFunctions = &vulkan_functions;
    vma_allocator_create_info.vulkanApiVersion = VK_API_VERSION_1_4;
    vma_allocator_create_info.flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;

    vmaCreateAllocator(&vma_allocator_create_info, &vma_allocator);

    init_semaphores();

    vk::DescriptorSetLayoutCreateInfo empty_set_layout_create_info = {};
    empty_set_layout_create_info.bindingCount = 0;

    vk_empty_descriptor_set_layout = vk_device.createDescriptorSetLayout(
        empty_set_layout_create_info
    );

    clean_thread = std::make_unique<CleanupThreadHandle>();
}

void RenderEngine::wait_device_free() {
    vk::Device device = vkb_device.device;
    vkb_device_lock.lock();
    device.waitIdle();
    vkb_device_lock.unlock();
}

void RenderEngine::release() {
    RenderEngine::wait_device_free();
    clean_thread = {};

    free_semaphores();
    vk::Device _device = vkb_device.device;

    for (auto &sem: vk_swap_chain_semaphores) {
        _device.destroy(sem);
    }

    vk_swap_chain_semaphores.clear();

    vkb_swap_chain.destroy_image_views(vk_swap_chain_views);
    vk_swap_chain_views.clear();

    destroy_swapchain(vkb_swap_chain);
    _device.destroy(vk_render_command_pool);
    _device.destroy(vk_transfer_command_pool);
    _device.destroy(vk_empty_descriptor_set_layout);

    vmaDestroyAllocator(vma_allocator);

    destroy_device(vkb_device);
    destroy_surface(vkb_instance, vk_surface);
    destroy_instance(vkb_instance);
}
