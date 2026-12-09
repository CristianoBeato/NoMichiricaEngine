
#include "Renderer/RendererLocal.hpp"
#include "Common/Common.hpp"
#include "CommandQueue.hpp"

/*
==============
crVkCommandQueue::crVkCommandQueue
==============
*/
crVkCommandQueue::crVkCommandQueue( const uint32_t in_family, const uint32_t in_index ) : 
    m_index( in_index ),
    m_family( in_family ),
    m_queue( nullptr ),
    m_commandPool( nullptr ),
    m_device( nullptr )
{
}

/*
==============
crVkCommandQueue::~crVkCommandQueue
==============
*/
crVkCommandQueue::~crVkCommandQueue( void )
{
    if ( m_semaphore )
    {
        vkDestroySemaphore( m_device, m_semaphore, k_allocationCallbacks );
        m_semaphore = nullptr;
    }

    if ( m_commandPool != nullptr )
    {
        vkDestroyCommandPool( m_device, m_commandPool, k_allocationCallbacks );
        m_commandPool = nullptr;
    }

    m_queue = nullptr;
    m_device = nullptr;
    m_family = 0;
    m_index = 0;
}

/*
==============
crVkCommandQueue::Init
==============
*/
bool crVkCommandQueue::Init( const VkDevice in_device )
{
    m_device = in_device;

    ///
    ///
    /// get device queue
    VkDeviceQueueInfo2 queueInfo{};
    queueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_INFO_2;
    queueInfo.pNext = nullptr;
    queueInfo.flags = 0;
    queueInfo.queueFamilyIndex = m_family;
    queueInfo.queueIndex = m_index;
    vkGetDeviceQueue2( m_device, &queueInfo, &m_queue );

    ///
    ///
    /// Create queue command pool
    VkCommandPoolCreateInfo commandPoolCI{};
    commandPoolCI.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    commandPoolCI.pNext = nullptr;
    commandPoolCI.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT; //
    commandPoolCI.queueFamilyIndex = m_family;
    auto result = vkCreateCommandPool( m_device, &commandPoolCI, k_allocationCallbacks, &m_commandPool );
    if ( result != VK_SUCCESS )
    {
        crCommon::Error( ERROR_RENDERER_VULKAN, "vkCreateCommandPool failed! %s\n", VulkanErrorString( result).c_str() );
        return false;
    }
    
    return true;    
}

/*
==============
crVkCommandQueue::ResetPool
==============
*/
void crVkCommandQueue::ResetPool(void) const
{
    auto result = vkResetCommandPool( m_device, m_commandPool, VK_COMMAND_POOL_RESET_RELEASE_RESOURCES_BIT );
    if( result != VK_SUCCESS )
        crCommon::Error( ERROR_RENDERER_VULKAN, VulkanErrorString( result ).c_str() );
}