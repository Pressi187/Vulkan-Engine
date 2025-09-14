#pragma once

// Linux Xlib support
#ifdef __linux__
#define VK_USE_PLATFORM_XLIB_KHR
#include <X11/Xlib.h>
#endif


#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

// GLFW native access
#ifdef _WIN32
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#elif __linux__
#define GLFW_EXPOSE_NATIVE_X11
#include <GLFW/glfw3native.h>
#endif

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

#include <iostream>
#include <vector>
#include <cstring>
#include <map>
#include <optional>

#include "debug_messenger.h"
#include "device.h"
#include "window.h"



class Engine{
    private:
        const uint32_t WINDOW_WIDTH = 800;
        const uint32_t WINDOW_HEIGHT = 600;

        const std::vector<const char*> validationLayers = {
            "VK_LAYER_KHRONOS_validation"
        };

        #ifdef NDEBUG
            const bool enableValidationLayers = false;
        #else
            const bool enableValidationLayers = true;
        #endif

    private:
        VkInstance instance;

        DebugMessenger* debugMessenger = nullptr;
        Device* device = nullptr;
        VulkanWindow* window = nullptr;

    public:
        void run();

    private:
        void initVulkan();
        void mainLoop();
        void cleanup();
    
    private:
        void createVulkanInstance();
        bool checkVulkanValidationLayerSupport();
        std::vector<const char*> getRequiredExtensions();
        
        void setupDebugMessenger();
};