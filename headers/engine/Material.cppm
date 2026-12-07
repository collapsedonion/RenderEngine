//
// Created by Onion on 02.12.2026.
//
module;

#ifdef __APPLE__
#include <cinttypes>
#include <string>
#include <memory>
#include <optional>
#endif

export module Material;

#ifdef __linux__
import std;
#endif
export import Image;

import dynamic_dispatchable_iterator;
import ShaderModule;
import GrowingDescriptorPool;

namespace RenderEngine
{
    export class Material {

        static const std::uint32_t GROUP_SIZE_X = 32;
        static const std::uint32_t GROUP_SIZE_Y = 32;
        static const std::uint32_t GROUP_SIZE_Z = 1;

        static constexpr std::string MATERIAL_OUTPUT_NAME = "material_output";

        std::shared_ptr<ShaderModule> _shader;
        std::unique_ptr<GrowingDescriptorPool> _my_pool;

    public:
        Material(
            std::shared_ptr<ShaderModule> &shader
        ) : _shader(shader) {
            _my_pool =
                    std::unique_ptr<GrowingDescriptorPool>(
                        new GrowingDescriptorPool(shader, 16)
                    );
        }

        std::shared_ptr<Image> compute_to_image(
            std::uint32_t width,
            std::uint32_t height,
            const std::string &shader_name,
            std::optional<Iterator<
                std::tuple<const std::string &, Resource *>
            > &> resource
        );
    };
}