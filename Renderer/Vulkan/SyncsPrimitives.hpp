
#pragma once

/// @brief GPU -> CPU Work signal
/// A fence signal the CPU that a GPU Work load has already reached 
/// a point in the workload. 
class crVkFence
{
public:
    crVkFence( void );
    ~crVkFence( void );
    bool                Create( const uint16_t in_frameCount, const bool in_signaled = false );
    void                Destroy( void );

    /// @brief Reset the server signal
    void                Reset( void ) const;

    /// @brief Wait for a server signal
    VkResult            Wait( const uint64_t in_timeout = UINT64_MAX ) const;
    VkResult            Status( void ) const;
    inline void         SwapFrame( void ) { m_frameID = ( m_frameID + 1 ) % m_frameCount; }
    inline VkFence      Fence( void ) const { return m_fences[m_frameID]; }
    inline operator     VkFence( void ) const { return m_fences[m_frameID]; }

private:
    uint16_t    m_frameID;
    uint16_t    m_frameCount;
    VkFence     m_fences[MAX_SMP_FRAMES];
    VkDevice    m_device;
};

typedef crVkFence* crVkFencep;

/// @brief GPU -> GPU Work Signal.
///
/// A semaphore signals to the GPU that a task
/// has been reached, synchronizing GPU operations
/// and preventing race conditions, memory overwriting, or simultaneous memory access.
class crVkSemaphore
{
public:
    virtual void                    SwapFrame( void );
    virtual VkSemaphore*            Pointer( void ) const { return nullptr; }
    virtual VkSemaphore             Semaphore( void ) const { return nullptr; }
    virtual VkSemaphoreSubmitInfo   SubmitInfo( void ) { return {}; }
    virtual operator    VkSemaphore( void ) const { return nullptr; }
    virtual operator    VkSemaphoreSubmitInfo( void ) const { return {};}
};
typedef crVkSemaphore* crVkSemaphorep;


/// @brief Manages a circular (Round-Robin) pool of N Vulkan semaphores.
///
/// Automatically switches to the next available semaphore with each call to
/// SwapFrames(), ensuring safe synchronization across multiple frames in flight
/// without reuse conflicts.
class crVkSemaphoreRoundRobin : public crVkSemaphore
{
public:
    crVkSemaphoreRoundRobin( void );
    ~crVkSemaphoreRoundRobin( void );
    bool                Create( const uint16_t in_frameCount );
    void                Destroy( void );

    /// @brief Send a client signal to Server
    void                Signal( void ) const;

    /// @brief Make client wait for a server signal
    VkResult            Wait( const uint64_t in_timeout = UINT64_MAX ) const;

    /// @brief Swap current semaphore to the nex 
    /// @param  
    virtual void         SwapFrame( void ) { m_frameID = ( m_frameID + 1 ) % m_frameCount; }

    virtual VkSemaphore*            Pointer( void ) const override { return const_cast<VkSemaphore*>( &m_semaphores[m_frameID] ); }
    virtual VkSemaphoreSubmitInfo   SubmitInfo( void ) override;
    virtual VkSemaphore             Semaphore( void ) const override { return m_semaphores[m_frameID]; }
    virtual operator                VkSemaphoreSubmitInfo( void ) const override;
    virtual operator                VkSemaphore( void ) const override { return m_semaphores[m_frameID]; }

private:
    uint16_t        m_frameID;
    uint16_t        m_frameCount;
    VkSemaphore     m_semaphores[MAX_SMP_FRAMES];
    VkDevice        m_device;
};

typedef crVkSemaphoreRoundRobin* crVkSemaphoreRoundRobinp;

/// @brief Encapsulates a Vulkan Semaphore Timeline (VK_SEMAPHORE_TYPE_TIMELINE).
///
/// It enables the tracking and synchronization of operations on the GPU and CPU via a
/// monotonically increasing counter, eliminating the need for multiple binary semaphores
/// to control frames or execution stages.
class crVkSemaphoreTimeline : public crVkSemaphore
{
public:
    crVkSemaphoreTimeline( void );
    ~crVkSemaphoreTimeline( void );
    bool                            Create( void );
    void                            Destroy( void );
    void                            Signal( const uint64_t in_value ) const;
    VkResult                        Wait( const uint64_t in_value, const uint64_t in_timeout = UINT64_MAX ) const;
    virtual void                    SwapFrame( void ) { m_timeline.fetch_add( 1 ); }
    inline uint64_t                 Timeline( void ) const { return m_timeline.load(); }
    virtual VkSemaphore*            Pointer( void ) const override { return const_cast<VkSemaphore*>( &m_semaphore ); }
    virtual VkSemaphoreSubmitInfo   SubmitInfo( void ) override;
    virtual VkSemaphore             Semaphore( void ) const override { return m_semaphore; }
    virtual operator                VkSemaphoreSubmitInfo( void ) const override;
    virtual operator                VkSemaphore( void ) const override { return m_semaphore; }

private:
    std::atomic<uint64_t>   m_timeline;
    VkSemaphore             m_semaphore;
    VkDevice                m_device;
};


typedef crVkSemaphoreTimeline* crVkSemaphoreTimelinep;