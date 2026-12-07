//
// Created by Onion on 02.12.2026.
//
module;

#ifdef __APPLE__
#include <ranges>
#include <cmath>
#include <memory>
#endif

#include <re_typedefs.h>

module Material;

import Dispatchers;
import Transporters;

using namespace RenderEngine;

std::shared_ptr<Image> Material::compute_to_image(
    std::uint32_t width,
    std::uint32_t height,
    const std::string& shader_name,
    std::optional<Iterator<std::tuple<const std::string&, Resource*>>&> resource)
{
    if (!_shader->contains_compute_pipeline(
        shader_name
    ))
    {
        return {};
    }

    auto my_set = _my_pool->allocate_new_set(
        0
    );

    if (resource.has_value())
    {
        my_set->get_set()->write_bindings(
            resource.value()
        );
    }

    std::shared_ptr<Image> _buffered_image = Image::create(
        width, height,
        RE_IMAGE_FORMAT_FLOAT4,
        false,
        false,
        false
    );

    auto output_image = RangedIterator(
        std::views::single(
            std::tuple<const std::string&, Resource*>{
                MATERIAL_OUTPUT_NAME,
                _buffered_image.get()
            }
        )
    );

    my_set->get_set()->write_bindings(
        output_image
    );

    auto it = RangedIterator(
        std::views::single(
            my_set->get_set().get()
        )
    );

    dispatch_compute_shader(
        _shader,
        shader_name,
        it,
        std::ceil((float)width / GROUP_SIZE_X),
        std::ceil((float)height / GROUP_SIZE_Y),
        GROUP_SIZE_Z
    );

    std::shared_ptr<Image> _resulting_image = Image::create(
        width, height, RE_IMAGE_FORMAT_RGBA8, false, true, true
    );

    auto img_it = RangedIterator(
        std::views::single(
            ImageToImageInfo{
                _buffered_image,
                _resulting_image
            }
        )
    );

    transfer_image_to_image(
        img_it,
        [=]()
        {
            auto _bi = _buffered_image;
            _bi.reset();
            auto _set = my_set;
            _set.reset();
        }
    );

    return _resulting_image;
}
