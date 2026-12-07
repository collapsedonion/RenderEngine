//
// Created by Onion on 02.12.2026.
//
module;

#include <re_typedefs.h>

#ifdef __APPLE__
#include <optional>
#include <meta>
#include <format>
#include <memory>
#endif


module RenderTarget;

#ifdef __linux__
import std;
#endif

using namespace RenderEngine;

RenderTarget::RenderTarget(
    std::uint32_t width,
    std::uint32_t height,
    std::optional<std::pair<std::uint32_t, uint32_t>> separate_light_resolution
)
{
    this->_dimensions = {width, height};

    this->_color = Image::create(
        width,
        height,
        RE_IMAGE_FORMAT_RGBA8,
        false,
        true,
        true
    );

    this->_world_position = Image::create(
        width,
        height,
        RE_IMAGE_FORMAT_FLOAT4,
        false,
        true,
        true
    );

    this->_depth = Image::create(
        width,
        height,
        RE_IMAGE_FORMAT_DEPTH,
        false,
        false,
        false
    );

    this->_world_normals = Image::create(
        width,
        height,
        RE_IMAGE_FORMAT_FLOAT4,
        false,
        true,
        true
    );

    this->_material_data = Image::create(
        width,
        height,
        RE_IMAGE_FORMAT_FLOAT4,
        false,
        true,
        true
    );

    this->_light_map = Image::create(
        separate_light_resolution.has_value() ? separate_light_resolution.value().first : width,
        separate_light_resolution.has_value() ? separate_light_resolution.value().second : height,
        RE_IMAGE_FORMAT_FLOAT4,
        false,
        true,
        true
    );

    constexpr std::meta::info rt_info = ^^RenderTarget;
    constexpr std::meta::access_context current_context = std::meta::access_context::current();
    template for (constexpr auto field : std::define_static_array(
        std::meta::nonstatic_data_members_of(rt_info, current_context)))
    {
        if constexpr (std::meta::type_of(field) == ^^std::shared_ptr<Image>)
        {
            constexpr auto field_name = std::meta::identifier_of(field);
            _image_map.emplace(std::format("default.{}", field_name), this->[:field:]);
        }
    }
}


void RenderTarget::add_image_target(const std::string& name, std::pair<uint32_t, uint32_t> resolution)
{
    if (this->_image_map.contains(name))
    {
        return;
    }

    auto new_image_target = Image::create(
        resolution.first,
        resolution.second,
        RE_IMAGE_FORMAT_FLOAT4,
        true,
        true,
        true
    );

    this->_image_map.emplace(name, new_image_target);
}
