
#include "Renderer/RendererLocal.hpp"
#include "Common/Common.hpp"
#include "CommandBuffer.hpp"

/*
==============
crVkCommandBuffer::crVkCommandBuffer
==============
*/
crVkCommandBuffer::crVkCommandBuffer( void ) :
    m_frameID( 0 ),
    m_frameCount( 0 ),
    m_queue( nullptr )
{
}

/*
==============
crVkCommandBuffer::~crVkCommandBuffer
==============
*/
crVkCommandBuffer::~crVkCommandBuffer( void )
{
}

/*
==============
crVkCommandBuffer::Create
==============
*/
bool crVkCommandBuffer::Create( const uint32_t in_frameCount, const crVkCommandQueuep in_queue, const bool in_primary )
{
    auto device = crVkContext::Get()->GetRenderDevice();
    assert( device != nullptr );
    
    m_queue = in_queue;
    m_frameCount = in_frameCount;
    
    m_commandBuffers.SetNum( m_frameCount );

    // allocate command buffers
    VkCommandBufferAllocateInfo commandBufferAllocateCI{};
    commandBufferAllocateCI.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    commandBufferAllocateCI.pNext = nullptr;
    commandBufferAllocateCI.commandPool = m_queue->CommandPool();
    commandBufferAllocateCI.level = in_primary ? VK_COMMAND_BUFFER_LEVEL_PRIMARY : VK_COMMAND_BUFFER_LEVEL_SECONDARY;
    commandBufferAllocateCI.commandBufferCount = m_frameCount;
    VkResult result = vkAllocateCommandBuffers( *device, &commandBufferAllocateCI, m_commandBuffers );
    if( result != VK_SUCCESS )
    {
        crCommon::Error( ERROR_RENDERER_VULKAN, "crVkCommandBuffer::Create::vkAllocateCommandBuffers:%s\n", VulkanErrorString( result ).c_str() );
        return false;
    }

    return true;
}

/*
==============
crVkCommandBuffer::Destroy
==============
*/
void crVkCommandBuffer::Destroy( void )
{
    uint32_t i = 0;
    auto device = crVkContext::Get()->GetRenderDevice();
 
    if ( m_commandBuffers[0] != nullptr )
        vkFreeCommandBuffers( *device, m_queue->CommandPool(), m_frameCount, m_commandBuffers );
}

/*
==============
crVkCommandBuffer::Begin
==============
*/
void crVkCommandBuffer::BeginSubCommand( void )
{
    VkResult result = VK_SUCCESS;
    auto device = crVkContext::Get()->GetRenderDevice();

    VkCommandBufferInheritanceInfo inheritanceInfo{};
    inheritanceInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;
    inheritanceInfo.pNext = nullptr;
    inheritanceInfo.renderPass = nullptr;
    inheritanceInfo.subpass = 0;
    inheritanceInfo.framebuffer = nullptr;
    inheritanceInfo.occlusionQueryEnable = VK_FALSE;
    inheritanceInfo.queryFlags = 0;
    inheritanceInfo.pipelineStatistics = 0;

    ///
    /// Begin register commands in curren buffer
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.pNext = &inheritanceInfo;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT /*VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT*/; // we only submit one time per frame 
    result = vkBeginCommandBuffer( m_commandBuffers[m_frameID], &beginInfo );
    if( result != VK_SUCCESS )
        crCommon::Warning( "crVkCommandBuffer::Begin::vkBeginCommandBuffer FAILED to begin!\n" );

}

/*
==============
crVkCommandBuffer::Begin
==============
*/
void crVkCommandBuffer::Begin( void )
{
    VkResult result = VK_SUCCESS;
    auto device = crVkContext::Get()->GetRenderDevice();

    ///
    /// Reset the main render command buffer
    result = vkResetCommandBuffer( m_commandBuffers[m_frameID], 0 );
    if( result != VK_SUCCESS )
        crCommon::Warning( "crVkCommandBuffer::Begin::vkResetCommandBuffer::FAILED!\n" );

    ///
    /// Begin register commands in curren buffer
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT /*VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT*/; // we only submit one time per frame 
    result = vkBeginCommandBuffer( m_commandBuffers[m_frameID], &beginInfo );
    if( result != VK_SUCCESS )
        crCommon::Warning( "crVkCommandBuffer::Begin::vkBeginCommandBuffer FAILED to begin!\n" );
}

/*
==============
crVkCommandBuffer::Execute
==============
*/
void crVkCommandBuffer::Execute(const crVkCommandBuffer *in_commandBuffer)
{
    auto subcmd = in_commandBuffer->CommandBuffer();

    //
    // Finish record draw commands
    auto result = vkEndCommandBuffer( subcmd );
    if( result != VK_SUCCESS )
        crCommon::Error( ERROR_RENDERER_VULKAN, "vkCommandBuffer::Begin FAILED!\n" );

    vkCmdExecuteCommands( CommandBuffer(), 1, &subcmd );
}

/*
==============
crVkCommandBuffer::Submit
==============
*/
void crVkCommandBuffer::Submit(  const crVkSemaphorep in_imageAvailable, const crVkSemaphorep in_renderDone, const crVkFencep in_frameFence )
{
    VkResult result = VK_SUCCESS;

    //
    // Finish record draw commands
    result = vkEndCommandBuffer( m_commandBuffers[m_frameID] );
    if( result != VK_SUCCESS )
        crCommon::Error( ERROR_RENDERER_VULKAN, "vkCommandBuffer::Begin FAILED!\n" );

    ///
    /// Wait for semaphores
    /// We wait for swap chain aquire a image
    VkSemaphoreSubmitInfo wait = *in_imageAvailable;
    
    ///
    /// Signal semaphores
    /// Signal that render is done
    VkSemaphoreSubmitInfo signal = *in_renderDone;
    
    ///
    /// Set command buffer to be submited
    VkCommandBufferSubmitInfo   commandBufferSubmit{};
    commandBufferSubmit.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
    commandBufferSubmit.pNext = nullptr;
    commandBufferSubmit.commandBuffer = m_commandBuffers[m_frameID];
    commandBufferSubmit.deviceMask = 0;

    ///
    /// Sumit frame command buffer to GPU
    VkSubmitInfo2 submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2;
    submitInfo.waitSemaphoreInfoCount = 1;
    submitInfo.pWaitSemaphoreInfos = &wait;
    submitInfo.commandBufferInfoCount = 1;
    submitInfo.pCommandBufferInfos = &commandBufferSubmit;
    submitInfo.signalSemaphoreInfoCount = 1;
    submitInfo.pSignalSemaphoreInfos = &signal;
    result = vkQueueSubmit2( m_queue->Queue(), 1, &submitInfo, *in_frameFence );
    if( result != VK_SUCCESS )
        crCommon::Error( ERROR_RENDERER_VULKAN, "crVkCommandBuffer::Submit::vkQueueSubmit2 FAILED!\n" );
}

void crVkCommandBuffer::Submit(void)
{
    VkResult result = VK_SUCCESS;

    //
    // Finish record draw commands
    result = vkEndCommandBuffer( m_commandBuffers[m_frameID] );
    if( result != VK_SUCCESS )
        crCommon::Error( ERROR_RENDERER_VULKAN, "vkCommandBuffer::Begin FAILED!\n" );

    ///
    /// Set command buffer to be submited
    VkCommandBufferSubmitInfo   commandBufferSubmit{};
    commandBufferSubmit.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
    commandBufferSubmit.pNext = nullptr;
    commandBufferSubmit.commandBuffer = m_commandBuffers[m_frameID];
    commandBufferSubmit.deviceMask = 0;

    ///
    /// Sumit frame command buffer to GPU
    VkSubmitInfo2 submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2;
    submitInfo.waitSemaphoreInfoCount = 0;
    submitInfo.pWaitSemaphoreInfos = 0;
    submitInfo.commandBufferInfoCount = 0;
    submitInfo.pCommandBufferInfos = nullptr;
    submitInfo.signalSemaphoreInfoCount = 0;
    submitInfo.pSignalSemaphoreInfos = nullptr;
    result = vkQueueSubmit2( m_queue->Queue(), 1, &submitInfo, nullptr );
    if( result != VK_SUCCESS )
        idLib::Error( "crVkCommandBuffer::Submit::vkQueueSubmit2 FAILED!\n" );
}

/*
==============
crVkCommandBuffer::BufferMemoryBarriers
==============
*/
void crVkCommandBuffer::BufferMemoryBarriers( const VkBufferMemoryBarrier2* in_barriers, const uint32_t in_count )
{
    ///
	/// insert a state transition to destination
    VkDependencyInfo dependencyInfo{};
    dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
    dependencyInfo.pNext = nullptr;
    dependencyInfo.dependencyFlags = 0;
    dependencyInfo.memoryBarrierCount = 0;
    dependencyInfo.pMemoryBarriers = nullptr;
    dependencyInfo.bufferMemoryBarrierCount = in_count;
    dependencyInfo.pBufferMemoryBarriers = in_barriers;
    dependencyInfo.imageMemoryBarrierCount = 0;
    dependencyInfo.pImageMemoryBarriers = nullptr;
    vkCmdPipelineBarrier2( m_commandBuffers[m_frameID], &dependencyInfo );
}

/*
==============
crVkCommandBuffer::Begin
==============
*/
void crVkCommandBuffer::BindIndexBuffer( const crVkBuffer in_indexBuffer )
{
    vkCmdBindIndexBuffer( m_commandBuffers[m_frameID], *in_indexBuffer, 0, VK_INDEX_TYPE_UINT16 );
}

void crVkCommandBuffer::BindVertexBuffer(const crVkBuffer in_vertexBuffer, const uint64_t in_vertexStride );
{
    VkDeviceSize offset = 0;
    VkDeviceSize size = VK_WHOLE_SIZE;
    VkDeviceSize stride = in_vertexStride;
    VkBuffer buffer = *in_vertexBuffer;
    vkCmdBindVertexBuffers2(m_commandBuffers[m_frameID], 0, 1, &buffer, &offset, &size, &stride );
}