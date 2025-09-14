#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include <optional>
#include <iostream>
#include <map>

#include "window.h"

struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    bool isComplete() {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};

class Device {
    public:
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
        VkDevice device = VK_NULL_HANDLE;

        VkQueue graphicsQueue;
        VkQueue presentQueue;

        QueueFamilyIndices queueFamilyIndices;

        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;

        VulkanWindow& window;

        std::vector<const char*> deviceExtensions = {
            VK_KHR_SWAPCHAIN_EXTENSION_NAME
        };
    public:
        Device(VulkanWindow& window) : window(window) {}
        ~Device();
    public:
        void pickPhysicalDevice(VkInstance instance);
        void createLogicalDevice(VkInstance instance, bool enableValidationLayers, std::vector<const char*> validationLayers);
    private:
        int rateDeviceSuitability(VkPhysicalDevice device);
        QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
    public:
        std::vector<VkDeviceQueueCreateInfo> getQueueCreateInfos() const { return queueCreateInfos; }
};
