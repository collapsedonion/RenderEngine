//
// Created by Роман  Тимофеев on 04.05.2026.
//
module;

#include <cstdint>

#if defined(__APPLE__)
#include <utility>
#include <vulkan/vulkan.hpp>
#endif

export module synchronization;

#if defined(__linux__)
export import vulkan;
import std;
#endif

//initializes semaphore buffering system
export void init_semaphores();

//Returns next free semaphore
//If returned boolean is true caller must wait obtained semaphore
export std::pair<vk::Semaphore, bool> get_next_semaphore(
    uint32_t resource_count,
    vk::Semaphore ***resource_field
);

//Checks if semaphore is already waited by some function
export bool is_waited(vk::Semaphore* semaphore);

//Sets semaphore as not accessed
export void free_semaphore(vk::Semaphore* semaphore);

//Destroys all semaphores || deinitialize semaphore buffering system
export void free_semaphores();
