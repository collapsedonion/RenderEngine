//
// Created by Onion on 03.12.2026.
//

module;

#ifdef __APPLE__
#include <vulkan/vulkan.hpp>
#include <thread>
#endif

module cleanup_thread;

import render_engine_shares;

void RenderEngine::CleanupThreadHandle::clean_thread_body(CleanupThreadHandle* handle)
{
    vk::Device _device = vkb_device.device;

    while (handle->_t_running.load() || !handle->_clean_tasks.empty())
    {
        handle->_clean_task_mutex.lock();
        if (handle->_clean_tasks.empty())
        {

            handle->_clean_task_mutex.unlock();
            std::this_thread::sleep_for(std::chrono::microseconds(50));
            continue;
        }

        auto first_to_wait = handle->_clean_tasks.front();
        handle->_clean_tasks.pop();
        handle->_clean_task_mutex.unlock();

        auto _ = _device.waitForFences(
            first_to_wait.fence,
            true,
            std::numeric_limits<std::uint64_t>::max()
        );

        first_to_wait.cleanup_callback();

        vkb_device_lock.lock();
        _device.destroy(first_to_wait.fence);
        vkb_device_lock.unlock();
    }
}

RenderEngine::CleanupThreadHandle::CleanupThreadHandle()
{
    this->_t = std::thread(
        clean_thread_body,
        this
    );
}

RenderEngine::CleanupThreadHandle::~CleanupThreadHandle()
{
    _t_running = false;
    _t.join();
}
