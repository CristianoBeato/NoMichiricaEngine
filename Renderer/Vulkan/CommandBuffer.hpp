
#pragma once

typedef class crVkBuffer*           crVkBufferp;
typedef class crVkCommandQueue*     crVkCommandQueuep;
typedef class crVkCommandBuffer*    crVkCommandBufferp;
class crVkCommandBuffer
{
public:
    crVkCommandBuffer( void );
    ~crVkCommandBuffer( void );

    /// @brief Create a new command buffer
    /// @param in_frameCount number of
    /// @return true on success
    bool                        Create( const uint32_t in_frameCount, const crVkCommandQueuep in_queue, const bool in_primary = true );
    void                        Destroy( void );
    void                        Begin( void );
    void                        BeginSubCommand( void );
    void                        Execute( const crVkCommandBuffer* in_commandBuffer );
    void                        Submit( const crVkSemaphorep in_imageAvailable, const crVkSemaphorep in_renderDone, const crVkFencep in_frameFence );
    void                        Submit( void );
    void                        BufferMemoryBarriers( const VkBufferMemoryBarrier2* in_barriers, const uint32_t in_count );
    void                        BindIndexBuffer( const crVkBufferp in_indexBuffer );
    void                        BindVertexBuffer( const crVkBufferp in_vertexBuffer, const uint64_t in_vertexStride );
    inline void                 SwapFrame( void ) { m_frameID = ( m_frameID + 1 ) % m_frameCount; }
    inline VkCommandBuffer      CommandBuffer( void ) const { return m_commandBuffers[m_frameID]; }
    inline operator VkCommandBuffer( void ) const { return m_commandBuffers[m_frameID]; }

private:
    uint16_t                        m_frameID;
    uint16_t                        m_frameCount;
    crVkCommandQueuep               m_queue;
    crList<VkCommandBuffer>         m_commandBuffers;
};

