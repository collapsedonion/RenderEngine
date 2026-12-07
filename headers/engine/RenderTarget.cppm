//
// Created by Onion on 02.12.2026.
//
module;

#ifdef __APPLE__
#include <unordered_map>
#include <memory>
#include <optional>
#endif

export module RenderTarget;

#ifdef __linux__
import std;
#endif
export import Image;
import dynamic_dispatchable_iterator;

namespace  RenderEngine
{
    export class RenderTarget {
        std::shared_ptr<Image> _color;
        std::shared_ptr<Image> _depth;
        std::shared_ptr<Image> _world_position;
        std::shared_ptr<Image> _world_normals;
        std::shared_ptr<Image> _light_map;
        std::shared_ptr<Image> _material_data;

        std::unordered_map<std::string, std::shared_ptr<Image>> _image_map = {};

        std::pair<std::uint32_t, std::uint32_t> _dimensions;

    public:
        RenderTarget(
            std::uint32_t width,
            std::uint32_t height,
            std::optional<std::pair<std::uint32_t, std::uint32_t>> separate_light_resolution = {}
        );

        void add_image_target(
            const std::string& name,
            std::pair<std::uint32_t, std::uint32_t> resolution
        );

        auto get_images() {
            auto collection = std::array<Image *, 4>{
                _color.get(),
                _world_position.get(),
                _world_normals.get(),
                _material_data.get()
            };

            return RangedIterator(collection);
        }

        bool contains_path(const std::string& path)
        {
            return _image_map.contains(path);
        }

        std::shared_ptr<Image> get_light_map() {
            return _light_map;
        }

        std::shared_ptr<Image> get_world_position() {
            return _world_position;
        }

        std::shared_ptr<Image> get_world_normals() {
            return _world_normals;
        }

        auto get_dimensions() {
            return _dimensions;
        }

        std::shared_ptr<Image> get_depth_image() {
            return _depth;
        }

        std::shared_ptr<Image> get_material_data() {
            return _material_data;
        }

        RenderTarget(RenderTarget &s) = default;

        RenderTarget(RenderTarget &&s) = default;

        std::optional<std::shared_ptr<Image>> get_image_by_path(
            const std::string& path
        ) {
            auto iterator_to_image = _image_map.find(path);

            if (iterator_to_image != _image_map.end())
            {
                return {iterator_to_image->second};
            }

            return {};
        }
    };
}