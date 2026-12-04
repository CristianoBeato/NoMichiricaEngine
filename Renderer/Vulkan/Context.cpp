
#include "Renderer/RendererLocal.hpp"
#include "Context.hpp"

crVulkanContextp crVulkanContext::Get(void)
{
    static crVulkanContext gVulkanContext = crVulkanContext();
    return &gVulkanContext;
}

crVulkanContext::crVulkanContext( void )
{
}

crVulkanContext::~crVulkanContext( void )
{
}
