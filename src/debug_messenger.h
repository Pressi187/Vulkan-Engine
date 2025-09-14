#pragma once
#include <vulkan/vulkan.h>

class DebugMessenger {
public:
    DebugMessenger(VkInstance instance, bool enableValidationLayers);
    ~DebugMessenger();

    VkDebugUtilsMessengerEXT get() const { return debugMessenger; }

private:
    VkInstance instance;
    VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
    bool enabled;

    // Helper functions inside the class
    void setup();
    void cleanup();
    VkResult createDebugUtilsMessengerEXT(
        const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo);
    void destroyDebugUtilsMessengerEXT();

    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, 
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, 
        void* pUserData);

    void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
};
