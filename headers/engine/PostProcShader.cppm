//
// Created by Onion on 02.12.2026.
//
module;

#ifdef __APPLE__
#include <cinttypes>
#include <unordered_map>
#include <memory>
#endif

export module PostProcShader;

#ifdef __linux__
import std;
#endif

export import RenderTarget;
import GrowingDescriptorPool;

import ShaderModule;

namespace RenderEngine
{
    export class PostProcShader
    {
        static const std::uint32_t GROUP_SIZE_X = 32;
        static const std::uint32_t GROUP_SIZE_Y = 32;
        static const std::uint32_t GROUP_SIZE_Z = 1;

        std::unordered_map<std::string, std::string> _image_resource_mapping;
        std::string _output_image;
        std::shared_ptr<ShaderModule> _shader;
        std::unique_ptr<GrowingDescriptorPool> _descriptor_pool;

        std::shared_ptr<GrowingDescriptorPool::ManagedDescriptorSet>
        fill_descriptor_set(
            RenderTarget& render_target
        );

    public:
        PostProcShader(
            std::shared_ptr<ShaderModule>& module, //module containing postprocess functions
            std::unordered_map<std::string, std::string> mapping, //Mapping of postprocess inputs
            std::string  output_image
        ) :_shader(module), _image_resource_mapping(std::move(mapping)), _output_image(std::move(output_image))
        {
            _descriptor_pool = std::make_unique<GrowingDescriptorPool>(
                _shader, 16
            );
        }

        void apply_to_render_target(
            const std::string& shader_name,
            RenderTarget& render_target
        );

        //If module contains only one compute shader calls it without name
        void apply_to_render_target(
           RenderTarget& render_target
       );
    };
}