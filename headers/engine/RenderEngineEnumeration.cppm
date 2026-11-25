//
// Created by Роман  Тимофеев on 18.08.2026.
//
module;
#ifdef __APPLE__
#include <cinttypes>
#endif

export module RenderEngineEnumeration;

#ifdef __linux__
import std;
#endif

export namespace RenderEngine {

    enum class ColoringType : std::uint32_t {
        UV_AS_COLOR = 0b0001,
        COLORED = 0b0010,
        TEXTURED = 0b0100
    };

    enum class SceneResolutionSource : std::uint8_t {
        MANUAL = 0x0,
        WINDOW = 0x1,
        RENDER_TARGET = 0x2
    };

    enum class LightSourceType : std::uint32_t {
        DIRECTIONAL = 0b0001,
        SPOT = 0b0010,
        POINT = 0b0100
    };
}
