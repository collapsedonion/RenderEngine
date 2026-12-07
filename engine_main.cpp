//
// Created by Роман  Тимофеев on 18.08.2026.
//

#ifdef __APPLE__
#include <functional>
#include <format>
#endif

#include "glm/matrix.hpp"
#include <glm/ext/matrix_transform.hpp>

#include <GLFW/glfw3.h>

#ifdef __linux__
import std;
#endif

import RenderManager;
import WindowManager;
import resource_lib;
import render_engine;
import RenderEngineEnumeration;

using namespace RenderEngine;

double angle_theta = 0.0;
double angle_phi = 0.0; //XZ plane

float move_forward = 0.0;
float move_side = 0.0;

glm::vec3 position = {0, 0, 0};

int main()
{
    WindowManager::start();

    WindowManager::set_mouse_captured();

    WindowManager::add_mouse_callback(
        "mouse_1",
        [&](WindowManager::MouseState ms)
        {
            angle_theta = std::clamp(angle_theta += ms.delta_y / 1000.0, -std::numbers::pi / 2.0,
                                     std::numbers::pi / 2.0);
            angle_phi -= ms.delta_x / 1000.0;
        }
    );

    WindowManager::add_key_callback(
        "key_board_1",
        [&](std::uint32_t key, bool pressed)
        {
            switch (key)
            {
            case GLFW_KEY_W:
                move_forward += pressed ? 1.0 : -1.0;
                break;

            case GLFW_KEY_S:
                move_forward -= pressed ? 1.0 : -1.0;
                break;

            case GLFW_KEY_A:
                move_side -= pressed ? 1.0 : -1.0;
                break;

            case GLFW_KEY_D:
                move_side += pressed ? 1.0 : -1.0;
                break;

            default:
                break;
            }
        }
    );

    RenderManager::init(
        "../shaders/compiled/engine_geometry_pass.spv",
        "../shaders/compiled/engine_light_pass.spv"
    );

    RenderManager::add_new_image_target(
        "composer.output",
        1920,
        1080
    );

    RenderManager::add_material(
        "../shaders/compiled/engine_default_materials.spv",
        "DEFAULT"
    );

    RenderManager::add_post_proc_shader(
        "../shaders/compiled/engine_composers.spv",
        "COMPOSERS",
        {
            {"default._light_map", "light"},
            {"default._color", "color"}
        },
        "composer.output"
    );

    RenderManager::add_post_proc_shader(
        "../shaders/compiled/engine_gamma_correct.spv",
        "GAMMA_CORRECT",
        {
            {"composer.output", "input"}
        },
        "composer.output"
    );

    auto gradient = RenderManager::compute_material(
        "DEFAULT",
        "check_board_place_holder",
        400,
        400
    );

    RenderManager::add_render_target(
        "main_rt",
        1920,
        1080
    );

    ResourceLib::load_resources_from_json(
        "../engine_res.json"
    );

    RenderManager::add_scene(
        "main_scene"
    );

    RenderManager::set_scene_fov("main_scene", 90);

    for (uint32_t i = 0; i < 50; i++)
    {
        std::string name = std::format("teapot_{}", i);

        RenderManager::add_render_object_to_scene(
            "main_scene",
            name,
            i % 3 == 0 ? "teapot_model_0" : "pig_0"
        );

        RenderManager::set_render_objects_color(
            "main_scene",
            name,
            glm::vec3(0, 0.5, 0.5)
        );

        if (i % 3 == 0)
        {
            RenderManager::set_render_objects_texture(
                "main_scene",
                name,
                ResourceLib::get_loaded_texture("bricks_text")
            );
        }
        else
        {
            RenderManager::set_render_objects_texture(
                "main_scene",
                name,
                gradient
            );
        }

        RenderManager::set_render_objects_coloring_type(
            "main_scene",
            name,
            ColoringType::TEXTURED
        );
    }

    RenderManager::set_scene_aspect_source(
        "main_scene",
        SceneResolutionSource::WINDOW
    );

    auto translate_mat = glm::translate(
        glm::mat4x4(1.0f),
        glm::vec3(0.0f, 1.0f, -10.0f)
    );

    auto rotate_mat = glm::rotate(
        glm::mat4x4(1.0f),
        glm::radians(90.0f),
        glm::vec3(1, 0, 0)
    );


    RenderManager::add_light_source(
        "main_scene",
        "test_dir",
        LightSourceType::DIRECTIONAL
    );

    RenderManager::set_light_source_color(
        "main_scene",
        "test_dir",
        glm::vec3(0, 0, 1.0)
    );

    RenderManager::add_light_source(
        "main_scene",
        "test_point",
        LightSourceType::POINT
    );

    RenderManager::set_light_source_transform(
        "main_scene",
        "test_point",
        glm::vec3(0, 0, -10.0),
        glm::vec3(0.0)
    );

    RenderManager::set_light_source_damping_coeffs(
        "main_scene",
        "test_point",
        200,
        1,
        0,
        2
    );

    RenderManager::add_light_source(
        "main_scene",
        "test_spot",
        LightSourceType::SPOT
    );

    RenderManager::set_light_source_color(
        "main_scene",
        "test_spot",
        glm::vec3(0, 1, 0)
    );

    RenderManager::set_light_source_damping_coeffs(
        "main_scene",
        "test_spot",
        200,
        1,
        0,
        2
    );

    RenderManager::set_light_source_color(
        "main_scene",
        "test_point",
        glm::vec3(1.0, 0.0, 0.0)
    );
    float time_passed = 0.0;

    RenderManager::start_loop(
        [=, &time_passed](double dt)
        {
            time_passed += dt;

            glm::vec3 dir_forward = {
                cos(angle_theta) * sin(angle_phi),
                sin(angle_theta),
                cos(angle_theta) * cos(angle_phi)
            };

            glm::vec3 dir_sideways = {
                cos(angle_phi),
                0.0,
                -sin(angle_phi)
            };


            RenderManager::set_light_source_transform(
                "main_scene",
                "test_spot",
                glm::vec3(0.0, 0, 5),
                normalize(glm::vec3(cos(time_passed * 4.0f), sin(time_passed * 4.0f), 1.0))
            );

            position += dir_forward * move_forward * 5.0f * static_cast<float>(dt);
            position -= dir_sideways * move_side * 5.0f * static_cast<float>(dt);

            RenderManager::set_scene_camera_eye(
                "main_scene",
                position
            );

            RenderManager::set_scene_camera_position(
                "main_scene",
                position + dir_forward
            );

            for (uint32_t i = 0; i < 50; i++)
            {
                std::string name = std::format("teapot_{}", i);

                auto transform =
                    glm::translate(
                        glm::mat4x4(1.0f),
                        glm::vec3(-3.0 + (i % 2) * 7.0f, 5.0f * sin(time_passed + i / 2), -6.0 + 6.0 * (i / 2))) *
                    translate_mat *
                    rotate_mat;

                RenderManager::set_render_objects_transform(
                    "main_scene",
                    name,
                    transform
                );
            }

            RenderManager::render_scene_to_target(
                "main_rt",
                "main_scene"
            );

            RenderManager::bake_light_to_target(
                "main_rt",
                "main_scene"
            );

            RenderManager::apply_post_proc_shader_to_render_target(
                "COMPOSERS",
                "light_and_color",
                "main_rt"
            );

            if (RenderEngine::gamma_correction_required())
            {
                RenderManager::apply_post_proc_shader_to_render_target(
                    "GAMMA_CORRECT",
                    "main_rt"
                );
            }

            RenderManager::display_render_target(
                "main_rt",
                "composer.output"
            );
            return false;
        }
    );

    gradient.reset();

    RenderManager::stop();
    WindowManager::stop();

    return 0;
}
