#pragma once

#include <vulkan/vulkan.h>
#include <iostream>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <vulkan/vulkan.h>

class VulkanWindow {
    private:
        VkInstance instance;

        GLFWwindow* window;
        VkSurfaceKHR surface;

    public:
        VulkanWindow(uint32_t width, uint32_t height, const std::string& title, VkInstance instance);
        ~VulkanWindow();

    private:
        void initWindow(uint32_t width, uint32_t height, const std::string& title);

    public:
        GLFWwindow* getGLFWwindow() const {return window; }
        VkSurfaceKHR getVkSurface() const {return surface; }
};