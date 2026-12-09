
#include "Renderer/RendererLocal.hpp"
#include "Common/Common.hpp"
#include "SyncsPrimitives.hpp"


/*
================
crVkFence::crVkFence
================
*/
crVkFence::crVkFence( void ) : 
    m_frameID( 0 ),
    m_frameCount( 0 ),
    m_device( nullptr )
{
}

/*
================
crVkFence::~crVkFence
================
*/
crVkFence::~crVkFence( void )
{
    Destroy();
}

/*
================
crVkFence::Create
================
*/
bool crVkFence::Create( const uint16_t in_frameCount, const bool in_signaled )
{
    auto device = crVkContext::Get()->GetRenderDevice();
    m_device = *device;
    m_frameCount = in_frameCount;

    VkFenceCreateInfo fenceCI{};
    fenceCI.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceCI.pNext = nullptr;
    fenceCI.flags = in_signaled ? VK_FENCE_CREATE_SIGNALED_BIT: 0; /// create a fence already signaled

    for ( uint32_t i = 0; i < m_frameCount; i++)
    {
        auto result = vkCreateFence( m_device, &fenceCI, k_allocationCallbacks, &m_fences[i] );
        if( result != VK_SUCCESS )
        {
            crCommon::Error( ERROR_RENDERER_VULKAN, "crVkFence::Create::vkCreateFence Failed %s\n", VulkanErrorString( result ).c_str() );
            return false;
        }
    }
    
    return true;
}

/*
================
crVkFence::Destroy
================
*/
void crVkFence::Destroy(void)
{
    vkResetFences( m_device, m_frameCount, m_fences );
    for ( uint32_t i = 0; i < m_frameCount; i++)
    {
        if ( m_fences[i] == nullptr )
            continue; 

        vkDestroyFence( m_device, m_fences[i], k_allocationCallbacks );
        m_fences[i] = nullptr;
    }        
    
    m_frameCount = 0;
    m_frameID = 0;
    m_device = nullptr;
}

/*
================
crVkFence::Reset
================
*/
void crVkFence::Reset( void ) const
{
    VkResult result = vkResetFences( m_device, 1, &m_fences[m_frameID] );
    if ( result != VK_SUCCESS )
        crCommon::Warning( "crVkFence::Reset Failed! %s\n", VulkanErrorString( result ).c_str() );
}

VkResult crVkFence::Wait( const uint64_t in_timeout ) const
{
    return vkWaitForFences( m_device, 1, &m_fences[m_frameID], VK_TRUE, in_timeout );
}

VkResult crVkFence::Status( void ) const
{
    return vkGetFenceStatus( m_device, m_fences[m_frameID] );
}

/*
==========================
crVkSemaphoreRoundRobin::crVkSemaphoreRoundRobin
==========================
*/
crVkSemaphoreRoundRobin::crVkSemaphoreRoundRobin( void ) :
    m_frameID( 0 ),
    m_frameCount( 0 ),
    m_device( nullptr )
{
}

crVkSemaphoreRoundRobin::~crVkSemaphoreRoundRobin( void )
{
    Destroy();
}

bool crVkSemaphoreRoundRobin::Create( const uint16_t in_frameCount )
{
    auto device = crVkContext::Get()->GetRenderDevice();
    m_device = *device;
    m_frameCount = in_frameCount;

    VkSemaphoreCreateInfo semaphoreCI{};
    semaphoreCI.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    semaphoreCI.pNext = nullptr;
    semaphoreCI.flags = 0;

    for ( uint32_t i = 0; i < m_frameCount; i++ )
    {
        auto result = vkCreateSemaphore( m_device, &semaphoreCI, k_allocationCallbacks, &m_semaphores[i] );
        if ( result != VK_SUCCESS )
        {
            crCommon::Warning( "crVkFence::Reset Failed! %s\n", VulkanErrorString( result ).c_str() );
            return false;
        }
    }
    
    return true;
}

void crVkSemaphoreRoundRobin::Destroy(void)
{
    for ( uint32_t i = 0; i < m_frameCount; i++)
    {
        /// ignore if null
        if( m_semaphores[i] == nullptr )
            continue;
            
        vkDestroySemaphore( m_device, m_semaphores[i], k_allocationCallbacks );
        m_semaphores[i] = nullptr;
    }
    
    m_frameID = 0;
    m_frameCount = 0;
    m_device = 0;
}

void crVkSemaphoreRoundRobin::Signal(void) const
{
    VkSemaphoreSignalInfo semaphoreSignal{};
    semaphoreSignal.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SIGNAL_INFO;
    semaphoreSignal.pNext = nullptr;
    semaphoreSignal.semaphore = m_semaphores[m_frameID];
    semaphoreSignal.value = 0;
    auto result = vkSignalSemaphore( m_device, &semaphoreSignal );
    if ( result != VK_SUCCESS )
        crCommon::Warning( "crVkSemaphoreRoundRobin::Signal Failed! %s\n", VulkanErrorString( result ).c_str() );
}

VkResult crVkSemaphoreRoundRobin::Wait( const uint64_t in_timeout ) const
{
    VkSemaphoreWaitInfo semaphoreWait{};
    semaphoreWait.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO;
    semaphoreWait.pNext = nullptr;
    semaphoreWait.flags = 0;
    semaphoreWait.semaphoreCount = 1;
    semaphoreWait.pSemaphores = &m_semaphores[m_frameID];
    semaphoreWait.pValues = 0;
    return vkWaitSemaphores( m_device, &semaphoreWait, in_timeout );
}

VkSemaphoreSubmitInfo crVkSemaphoreRoundRobin::SubmitInfo( void )
{
    VkSemaphoreSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    submit.pNext = nullptr;
    submit.semaphore = m_semaphores[m_frameID];
    submit.value = 0;
    submit.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT; 
    submit.deviceIndex = 0; // TODO get it 
    return submit;
}

crVkSemaphoreRoundRobin::operator VkSemaphoreSubmitInfo( void ) const
{
    VkSemaphoreSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    submit.pNext = nullptr;
    submit.semaphore = m_semaphores[m_frameID];
    submit.value = 0;
    submit.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT; 
    submit.deviceIndex = 0; // TODO get it 
    return submit;
}

/*
==========================
crVkSemaphoreTimeline::crVkSemaphoreTimeline
==========================
*/
crVkSemaphoreTimeline::crVkSemaphoreTimeline( void ) : 
    m_timeline( 0 ),
    m_semaphore( nullptr )
{
}

crVkSemaphoreTimeline::~crVkSemaphoreTimeline( void )
{
}

bool crVkSemaphoreTimeline::Create(void)
{
    auto device = crVkContext::Get()->GetRenderDevice();
    m_device = *device;

    VkSemaphoreTypeCreateInfo typeCreateInfo{};
    typeCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO;
    typeCreateInfo.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE;
    typeCreateInfo.initialValue = 0; // initial value

    VkSemaphoreCreateInfo semaphoreCI{};
    semaphoreCI.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    semaphoreCI.pNext = &typeCreateInfo;
    auto result = vkCreateSemaphore( m_device, &semaphoreCI, k_allocationCallbacks, &m_semaphore );
    if ( result != VK_SUCCESS )
    {
        crCommon::Warning( "crVkFence::Reset Failed! %s\n", VulkanErrorString( result ).c_str() );
        return false;
    }

    return true;
}

void crVkSemaphoreTimeline::Destroy(void)
{
    if ( m_semaphore != nullptr )
    {
        vkDestroySemaphore( m_device, m_semaphore, k_allocationCallbacks );
        m_semaphore = nullptr;
    }
    
    m_device = nullptr; 
    m_timeline = 0;    
}

void crVkSemaphoreTimeline::Signal(const uint64_t in_value) const
{
    VkSemaphoreSignalInfo semaphoreSignal{};
    semaphoreSignal.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SIGNAL_INFO;
    semaphoreSignal.pNext = nullptr;
    semaphoreSignal.semaphore = m_semaphore;
    semaphoreSignal.value = in_value;
    auto result = vkSignalSemaphore( m_device, &semaphoreSignal );
    if ( result != VK_SUCCESS )
        crCommon::Warning( "crVkSemaphoreRoundRobin::Signal Failed! %s\n", VulkanErrorString( result ).c_str() );
}

VkResult crVkSemaphoreTimeline::Wait(const uint64_t in_value, const uint64_t in_timeout) const
{
    VkSemaphoreWaitInfo semaphoreWait{};
    semaphoreWait.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO;
    semaphoreWait.pNext = nullptr;
    semaphoreWait.flags = 0;
    semaphoreWait.semaphoreCount = 1;
    semaphoreWait.pSemaphores = &m_semaphore;
    semaphoreWait.pValues = &in_value;
    return vkWaitSemaphores( m_device, &semaphoreWait, in_timeout );
}

VkSemaphoreSubmitInfo crVkSemaphoreTimeline::SubmitInfo(void)
{
    VkSemaphoreSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    submit.pNext = nullptr;
    submit.semaphore = m_semaphore;
    submit.value = m_timeline;
    submit.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT; 
    submit.deviceIndex = 0; // TODO get it 
    return submit;
}

crVkSemaphoreTimeline::operator VkSemaphoreSubmitInfo(void) const
{
    VkSemaphoreSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    submit.pNext = nullptr;
    submit.semaphore = m_semaphore;
    submit.value = m_timeline;
    submit.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT; 
    submit.deviceIndex = 0; // TODO get it 
    return submit;    
}