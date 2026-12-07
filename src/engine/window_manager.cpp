//
// Created by Onion on 03.12.2026.
//
module;

#include <GLFW/glfw3.h>

#ifdef __APPLE__
#include <unordered_map>
#include <cinttypes>
#include <format>
#include <functional>
#endif

module WindowManager;

#ifdef __linux__
import std;
#endif

using namespace RenderEngine;

GLFWwindow* WindowManager::_window_handle = nullptr;
WindowManager::MouseState WindowManager::_last_mouse_state = {};
std::unordered_map<
            std::string,
            std::function<void(WindowManager::MouseState)>
> WindowManager::_registered_mouse_callbacks = {};


std::unordered_map<
    std::string,
    std::function<void(std::uint32_t, bool)> //Code and state true if Pressed, false if Released
> WindowManager::_registered_key_callbacks = {};

void WindowManager::mouse_pos_callback(GLFWwindow* window, double x, double y)
{
    _last_mouse_state.oldX = _last_mouse_state.newX;
    _last_mouse_state.oldY = _last_mouse_state.newY;

    _last_mouse_state.newX = x;
    _last_mouse_state.newY = y;

    _last_mouse_state.delta_x = x - _last_mouse_state.oldX;
    _last_mouse_state.delta_y = y - _last_mouse_state.oldY;

    for (auto& callback : _registered_mouse_callbacks)
    {
        callback.second(_last_mouse_state);
    }
}

void WindowManager::keyboard_callback(GLFWwindow* window, int key, int scan, int action, int mod)
{
    if (action == GLFW_REPEAT)
    {
        return;
    }

    for (auto& callback : _registered_key_callbacks)
    {
        callback.second(key, action == GLFW_PRESS);
    }
}

void WindowManager::start()
{
    //glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    if (!glfwInit())
    {
        const char* err;
        glfwGetError(&err);
        throw std::runtime_error(std::format("Failed to init GLFW: {}", err));
    }
    glfwInitVulkanLoader(vkGetInstanceProcAddr);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    _window_handle = glfwCreateWindow(
        800,
        600,
        "Engine",
        nullptr,
        nullptr
    );

    glfwGetCursorPos(_window_handle, &_last_mouse_state.newX, &_last_mouse_state.newY);
    glfwSetCursorPosCallback(_window_handle, mouse_pos_callback);
    glfwSetKeyCallback(_window_handle, keyboard_callback);
}

void WindowManager::stop()
{
    _registered_mouse_callbacks.clear();
    glfwDestroyWindow(_window_handle);
    glfwTerminate();
}

void WindowManager::set_mouse_captured(bool captured)
{
    glfwSetInputMode(_window_handle, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
}
