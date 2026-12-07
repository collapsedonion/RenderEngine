//
// Created by Onion on 03.12.2026.
//
module;

#ifdef __APPLE__
#include <mutex>
#include <queue>
#include <functional>
#include <vulkan/vulkan.hpp>
#endif

export module cleanup_thread;

#ifdef __linux__
import std;
import vulkan;
#endif

namespace RenderEngine
{
    export class CleanupThreadHandle
    {
        struct StoredCleanTask
        {
            vk::Fence fence;
            std::function<void()> cleanup_callback;
        };

        std::mutex _clean_task_mutex = {};
        std::queue<StoredCleanTask> _clean_tasks = {};

        std::atomic_bool _t_running = true;
        std::thread _t;

        static void clean_thread_body(CleanupThreadHandle* handle);

    public:
        void add_clean_task(
            vk::Fence fence,
            std::function<void()> callback
        )
        {
            std::lock_guard lock(_clean_task_mutex);

            this->_clean_tasks.emplace(StoredCleanTask{fence, std::move(callback)});
        }

        CleanupThreadHandle();
        ~CleanupThreadHandle();

    };
}