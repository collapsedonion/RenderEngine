//
// Created by Onion on 03.12.2026.
//
module;

#include <GLFW/glfw3.h>

#ifdef __APPLE__
#include <unordered_map>
#include <functional>
#include <cinttypes>
#endif

export module WindowManager;

#ifdef __linux__
import std;
#endif

namespace RenderEngine
{
    export class WindowManager
    {
    public:
        struct MouseState
        {
            double newX = 0.0;
            double newY = 0.0;

            double oldX = 0.0;
            double oldY = 0.0;

            double delta_x = 0.0;
            double delta_y = 0.0;
        };

    private:
        static GLFWwindow* _window_handle;
        static MouseState _last_mouse_state;

        static std::unordered_map<
            std::string,
            std::function<void(MouseState)>
        > _registered_mouse_callbacks;

        static std::unordered_map<
            std::string,
            std::function<void(std::uint32_t, bool)> //Code and state true if Pressed, false if Released
        > _registered_key_callbacks;

        static void mouse_pos_callback(GLFWwindow* window, double x, double y);
        static void keyboard_callback(GLFWwindow* window, int key, int scan, int action, int mod);

    public:
        static void start();
        static void stop();

        static void set_mouse_captured(bool captured = true);

        static void add_mouse_callback(
            const std::string& name,
            std::function<void(MouseState)> callback
        )
        {
            if (_registered_mouse_callbacks.contains(name))
            {
                return;
            }

            _registered_mouse_callbacks.emplace(name, callback);
        }

        static void remove_mouse_callback(
            const std::string& name
        )
        {
           _registered_mouse_callbacks.erase(name);
        }


        static void add_key_callback(
            const std::string& name,
            std::function<void(std::uint32_t, bool)> callback
        )
        {
            if (_registered_key_callbacks.contains(name))
            {
                return;
            }

            _registered_key_callbacks.emplace(name, callback);
        }

        static void remove_key_callback(
            const std::string& name
        )
        {
            _registered_key_callbacks.erase(name);
        }

        static GLFWwindow* get_window_handle()
        {
            return _window_handle;
        }
    };
}