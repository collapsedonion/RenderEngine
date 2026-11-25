//
// Created by Onion on 12.08.2026.
//
module;

#ifdef __APPLE__
#include <memory>
#include <span>
#endif

export module RenderObject;
export import Buffer;
export import DescriptorPool;

export namespace RenderEngine
{
    struct RenderObject
    {
        std::shared_ptr<RawBuffer> vertex_buffer;
        //Sets that will be bounded to pipeline during rendering
        std::span<std::weak_ptr<DescriptorPool::DescriptorSet>> sets;
    };
}
