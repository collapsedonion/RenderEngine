//
// Created by Onion on 02.12.2026.
//
module;

#ifdef __APPLE__
#include <vector>
#include <memory>
#include <string>
#include <ranges>
#include <cmath>
#endif

module PostProcShader;

import dynamic_dispatchable_iterator;
import Dispatchers;

using namespace RenderEngine;

std::shared_ptr<GrowingDescriptorPool::ManagedDescriptorSet> PostProcShader::fill_descriptor_set(RenderTarget& render_target)
{
    auto new_descriptor_set = _descriptor_pool->allocate_new_set(0);

    std::vector<std::tuple<const std::string&, Resource*>> image_bindings = {};

    for (auto& [image_path, image_target] : this->_image_resource_mapping)
    {
        auto image = render_target.get_image_by_path(image_path);

        if (!image.has_value())
        {
            continue;
        }

        std::tuple<std::string&, Resource*> new_bind = {
            image_target,
            image.value().get()
        };

        image_bindings.emplace_back(new_bind);
    }

    auto output = render_target.get_image_by_path(this->_output_image);

    std::string binding = "output";
    if (output.has_value())
    {
        image_bindings.emplace_back(
            binding,
            output.value().get()
        );
    }

    auto new_iterator = RangedIterator(std::views::all(image_bindings));

    new_descriptor_set->get_set()->write_bindings(
        new_iterator
    );

    return new_descriptor_set;
}

void PostProcShader::apply_to_render_target(const std::string& shader_name, RenderTarget& render_target)
{
    auto resource_set = this->fill_descriptor_set(
        render_target
    );

    auto set_it = RangedIterator(
        std::views::single(resource_set->get_set().get())
    );

    auto target_image_dimensions =
        render_target.get_image_by_path(this->_output_image).value()->get_extent();

    RenderEngine::dispatch_compute_shader(
        this->_shader,
        shader_name,
        set_it,
        std::ceil((float)target_image_dimensions.first / GROUP_SIZE_X),
        std::ceil((float)target_image_dimensions.second / GROUP_SIZE_Y),
        GROUP_SIZE_Z
    );
}

void PostProcShader::apply_to_render_target(RenderTarget& render_target)
{
    auto existing_pipelines = this->_shader->enumerate_compute_pipelines();

    if (existing_pipelines.size() != 1)
    {
        return;
    }

    const std::string& name = existing_pipelines[0];

    this->apply_to_render_target(
        name,
        render_target
    );
}
