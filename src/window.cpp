#include "window.h"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#ifdef _WIN32
    #define GLFW_EXPOSE_NATIVE_WIN32
    #define VK_USE_PLATFORM_WIN32_KHR
#elif __linux__
    #define GLFW_EXPOSE_NATIVE_X11
    #define VK_USE_PLATFORM_XLIB_KHR
#endif

#include <GLFW/glfw3native.h>

#include <vulkan/vulkan_xlib.h>

void VulkanWindow::initWindow(uint32_t width, uint32_t height, const std::string& title){
    glfwInit();

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); //Initialize GLFW without the OpenGL API
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); //Disable window resizing

    window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
}

VulkanWindow::VulkanWindow(uint32_t width, uint32_t height, const std::string& title, VkInstance instance){
    this->instance = instance;
    initWindow(width, height, title);

    #ifdef _WIN32
        VkWin32SurfaceCreateInfoKHR createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
        createInfo.hwnd = glfwGetWin32Window(window);
        createInfo.hinstance = GetModuleHandle(nullptr);

        if(vkCreateWin32SurfaceKHR(instance, &createInfo, nullptr, &surface) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create Win32 Vulkan surface!");
        }
    
    #elif __linux__
        VkXlibSurfaceCreateInfoKHR createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
        createInfo.dpy = glfwGetX11Display();
        createInfo.window = glfwGetX11Window(window);

        if(vkCreateXlibSurfaceKHR(instance, &createInfo, nullptr, &surface) != VK_SUCCESS){
            throw std::runtime_error("Failed to create X11 Vulkan surface!");
        }
    #endif
}

VulkanWindow::~VulkanWindow(){
    vkDestroySurfaceKHR(instance, surface, nullptr);
    glfwDestroyWindow(window);
}