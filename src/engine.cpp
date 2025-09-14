#include "engine.h"

void Engine::run(){
    initVulkan();
    mainLoop();
    cleanup();
}

void Engine::initVulkan() {
    createVulkanInstance();
    
    if(enableValidationLayers){
        debugMessenger = new DebugMessenger(instance, enableValidationLayers);
    }
    if (debugMessenger && instance != nullptr){
        std::cout << "Vulkan instance and debug messenger initialized successfully!" << std::endl;
    }

    window = new VulkanWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Engine", instance);

    device = new Device(*window);
    device->pickPhysicalDevice(instance);
    device->createLogicalDevice(instance, enableValidationLayers, validationLayers);

    std::cout << "GPU setup successful!" << std::endl;
}
void Engine::mainLoop() {
    while(!glfwWindowShouldClose(window->getGLFWwindow())){
        glfwPollEvents();
    }
}
void Engine::cleanup() {
    if(enableValidationLayers){
        delete debugMessenger;
        debugMessenger = nullptr;
    }

    delete device;
    device = nullptr;

    delete window;
    window = nullptr;

    vkDestroyInstance(instance, nullptr);

    glfwTerminate();
}


void Engine::createVulkanInstance(){
    //Check if requested validation layers exist, error if not
    if(enableValidationLayers && !checkVulkanValidationLayerSupport()){
        throw std::runtime_error("Validation layers requested, but not available!");
    }

    //Specify application information
    VkApplicationInfo appInfo {};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; //In Vulkan you have to explicitly specify the structure type
    appInfo.pApplicationName = "Engine";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_3;

    //Specify instance information for glfw extensions
    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions;
    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    auto extensions = getRequiredExtensions();
    createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames = extensions.data();
    

    //Enable validation layers if needed
    VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo {};
    if(enableValidationLayers){
        createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size()); //Cast because validationLayers.size() returns a 64 bit integer, Vulkan wants a 32 bit unsigned one
        createInfo.ppEnabledLayerNames = validationLayers.data();
    }
    else{
        createInfo.enabledLayerCount = 0;

        createInfo.pNext = nullptr;
    }

    //Finally create the Vulkan instance
    VkResult res = vkCreateInstance(&createInfo, nullptr, &instance);

    //Error if that fails
    if(res != VK_SUCCESS){
        throw std::runtime_error("Failed to create Vulkan instance!");
    }
}
bool Engine::checkVulkanValidationLayerSupport(){
    //List all layers
    uint32_t layerCount;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());
            
    for(const char* layerName: validationLayers){
        bool layerFound = false;

        for(const auto& layerProperties: availableLayers){
            if(strcmp(layerName, layerProperties.layerName) == 0){
                layerFound = true;
                break;
            }
        }
        if(!layerFound){
            return false;
        }
    }
    return true;
}

std::vector<const char*> Engine::getRequiredExtensions(){
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions;
    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

    #ifdef __linux__
        extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
        extensions.push_back(VK_KHR_XLIB_SURFACE_EXTENSION_NAME);
    #endif
    if(enableValidationLayers){
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    }

    return extensions;
}