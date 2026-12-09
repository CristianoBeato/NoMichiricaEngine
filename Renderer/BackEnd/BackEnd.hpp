
#pragma once

// Sua struct customizada em C++ e no GLSL
struct alignas( 16 ) crDrawCommand_t 
{
    /// The first 5 fields MUST follow the exact 
    /// order of VkDrawIndexedIndirectCommand
    uint32_t indexCount;
    uint32_t instanceCount;
    uint32_t firstIndex;
    int32_t  vertexOffset;
    uint32_t firstInstance;

    /// Custom engine draw properties
    uint32_t materialIndex;
    uint32_t transformIndex;
    uint32_t padding; /// It’s good to keep it aligned to 16 bytes (32 bytes total here)
};

inline constexpr size_t DRAW_COMMAND_SIZE = sizeof( crDrawCommand_t );

class crBackEnd
{
public:
    crBackEnd*  Get( void );

    crBackEnd( void );
    ~crBackEnd( void );

    void    StartUp( void );
    void    ShutDown( void );

    void    BeginFrame( void );
    void    SubmitFrame( void );
    void    RenderView( void );

    /// @brief Register a draw command in the indirec draw buffer
    /// @param in_indexCount 
    /// @param in_instanceCount 
    /// @param in_firstIndex 
    /// @param in_vertexOffset 
    /// @param in_firstInstance 
    /// @param in_materialIndex 
    /// @param in_transformIndex 
    void    Draw(   const uint32_t in_indexCount,
                    const uint32_t in_instanceCount,
                    const uint32_t in_firstIndex,
                    const int32_t  in_vertexOffset,
                    const uint32_t in_firstInstance,
                    const uint32_t in_materialIndex,
                    const uint32_t in_transformIndex );

    /// @brief Flush the rendering  
    void    FlushDraw( void );

private:
    uint32_t                m_indirecCommandsHead;
    uint32_t                m_indirecCommandsTail;
    crVkCommandBufferp      m_renderCommandBuffer;
    crVkFencep              m_renderDone;
    crVkSemaphorep          m_imageAvailable;
    crVkSemaphorep          m_frameAvailable;
    crvkSwapChainp          m_swapChain;
    crVkBufferp             m_indirecDrawBuffer;
};

