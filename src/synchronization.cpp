//
// Created by Onion on 22.07.2026.
//

module;

#include <cstdint>

#if defined(__APPLE__)
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <unordered_map>
#endif

module synchronization;

#if defined(__linux__)
import vulkan;
import std;
#endif
import render_engine_shares;

constexpr uint32_t SEMAPHORES_COUNT = 32;

//Stores data about semaphore usage
struct LastAccessResource {
    bool accessed = false;
    //Stored semaphore field of last resources that this semaphore been assigned to
    std::vector<vk::Semaphore **> semaphore;
};

vk::Semaphore allocated_semaphores[SEMAPHORES_COUNT] = {};
LastAccessResource semaphores_resources[SEMAPHORES_COUNT] = {};
std::unordered_map<vk::Semaphore *, uint32_t> semaphore_reverse_map{};

uint32_t last_allocated;

void init_semaphores() {
    last_allocated = SEMAPHORES_COUNT;

    vk::Device device = vkb_device.device;

    for (uint32_t i = 0; i < SEMAPHORES_COUNT; i++) {
        vk::SemaphoreCreateInfo info = {};

        allocated_semaphores[i] = device.createSemaphore(
            info
        );

        semaphores_resources[i] = {};

        semaphore_reverse_map.insert({&allocated_semaphores[i], i});
    }
}

std::pair<vk::Semaphore, bool> get_next_semaphore(
    uint32_t resource_count,
    vk::Semaphore ***resource_field
) {

    //Check if all semaphores already in use and begin reusing them
    if (last_allocated == 0) {
        last_allocated = SEMAPHORES_COUNT;
    }

    //Get pointer to next semaphore
    vk::Semaphore *new_semaphore = &allocated_semaphores[--last_allocated];

    //get info about resources that potentially signal this semaphore
    auto &last_resource = semaphores_resources[last_allocated];

    //Shows that this semaphore is used by someone and must be waited to use again
    bool wait = false;

    if (last_resource.accessed) {
        //Checks if resources still signaling this semaphore
        //If so, changes it to nullptr because resource will be waited to capture semaphore
        for (auto &res: last_resource.semaphore) {
            if (*res == new_semaphore) {
                *res = nullptr;
            }
        }

        last_resource.semaphore.clear();

        wait = true;
    }

    last_resource.semaphore.resize(resource_count);

    //Storing resources that will signal this semaphoree
    for (uint32_t i = 0; i < resource_count; i++) {
        *resource_field[i] = &allocated_semaphores[last_allocated];
        last_resource.semaphore[i] = resource_field[i];
    }

    last_resource.accessed = true;

    return {*new_semaphore, wait};
}

bool is_waited(vk::Semaphore* semaphore) {
   return semaphore_reverse_map.contains(semaphore) && !semaphores_resources[semaphore_reverse_map[semaphore]].accessed;
}

void free_semaphore(vk::Semaphore* semaphore) {
    if (semaphore_reverse_map.contains(semaphore)) {
        semaphores_resources[semaphore_reverse_map[semaphore]].accessed = false;
    }
}

void free_semaphores() {
    vk::Device device = vkb_device.device;
    for (auto &allocated_semaphore: allocated_semaphores) {
        device.destroy(allocated_semaphore);
    }
}
