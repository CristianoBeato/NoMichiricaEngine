
#pragma once

struct queueInfo_t
{
    bool        present = false;    // is a present queue
    bool        graphic = false;    // is a graphic queue
    bool        transfer = false;   // is a transfer queue
    bool        compute = false;    // compute queue 
    uint32_t    index = 0;          // queue index 
    uint32_t    family = 0;         // queue family
};

class crVkCommandQueue
{
public:
    crVkCommandQueue( const uint32_t in_family, const uint32_t in_index );
    ~crVkCommandQueue( void );
    bool            Init( const VkDevice in_device );
    void            ResetPool( void ) const;
    uint32_t        Index( void ) const { return m_index; }
    uint32_t        Family( void ) const { return m_index; }
    VkQueue         Queue( void ) const { return m_queue; }
    VkCommandPool   CommandPool( void ) const { return m_commandPool; }

private:
    uint32_t                m_index;        // index in the family 
    uint32_t                m_family;       // the family index
    VkQueue                 m_queue;        // queue hanlde
    VkCommandPool           m_commandPool;  // queue command pool
    VkSemaphore             m_semaphore;    // queue semaphore
    VkDevice                m_device;       // parent device
};

typedef crVkCommandQueue* crVkCommandQueuep;