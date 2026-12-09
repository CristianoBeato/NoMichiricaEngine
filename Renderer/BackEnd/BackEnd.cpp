
#include "Renderer/RendererLocal.hpp"
#include "BackEnd.hpp"

crBackEnd *crBackEnd::Get(void)
{
    static crBackEnd gBackEnd = crBackEnd();
    return &gBackEnd;
}

crBackEnd::crBackEnd(void)
{
}

crBackEnd::~crBackEnd( void )
{
}

void crBackEnd::StartUp(void)
{
    m_swapChain = new crvkSwapChain();
    auto renderer = crRenderer::Get();

    auto mode = renderer->CurrentMode();

    if( !m_swapChain->Create( mode.width, mode.height, mode.numBuffers, false ))
        throw std::runtime_error( "Failed to create SwapChain\n" );

    auto device = crVkContext::Get()->GetRenderDevice();
    auto graphic_queue = device->GraphicQueue();
    if( !graphic_queue )
        throw std::runtime_error( "No valid Graphic Queue Found\n" );

    m_renderCommandBuffer = new crVkCommandBuffer();
    if( !m_renderCommandBuffer->Create( mode.numBuffers, graphic_queue ) )
        throw std::runtime_error( "Failed to create graphic command buffer" );

    m_renderDone = new crVkFence();
    if( !m_renderDone->Create( mode.numBuffers, true ) )
        throw std::runtime_error( "Failed to create SwapChainFence\n" );
}

void crBackEnd::ShutDown(void)
{
    if( m_renderDone )
    {
        m_renderDone = nullptr;
        delete m_renderDone;
    }

    if( m_renderCommandBuffer )
    {
        m_renderCommandBuffer->Destroy();
        delete m_renderCommandBuffer;
    }

    if( m_swapChain )
    {
        m_swapChain->Destroy();
        delete m_swapChain;
    }
}

void crBackEnd::BeginFrame(void)
{
    /// Aquire swapchain next image
    m_swapChain->AcquireImage( m_imageAvailable );

    /// wait if not finished the frame parity
    auto result = m_renderDone->Wait();
    if( result == VK_SUCCESS )
        m_renderDone->Reset();

    /// Begin register command buffer
    m_renderCommandBuffer->Begin();
}

void crBackEnd::SubmitFrame(void)
{
    /// Finish register command buffers, and sumit to driver
    m_renderCommandBuffer->Submit( m_imageAvailable, m_frameAvailable, m_renderDone );
    
    /// Wait finish render to present to screen
    m_swapChain->Present( m_frameAvailable );

    /// Swap frames
    m_imageAvailable->SwapFrame();
    m_frameAvailable->SwapFrame();
    m_renderCommandBuffer->SwapFrame();
    m_renderDone->SwapFrame();
}

void crBackEnd::Draw(const uint32_t in_indexCount, const uint32_t in_instanceCount, const uint32_t in_firstIndex, const int32_t in_vertexOffset, const uint32_t in_firstInstance, const uint32_t in_materialIndex, const uint32_t in_transformIndex)
{
    m_indirecCommandsHead++;   
}

void crBackEnd::FlushDraw(void)
{
    /// Submit current stored command buffers
    uint32_t numCommands = m_indirecCommandsHead - m_indirecCommandsTail;
    VkDeviceSize commnadsOffset = m_indirecCommandsTail * DRAW_COMMAND_SIZE;
    vkCmdDrawIndexedIndirect( *m_renderCommandBuffer, *m_indirecDrawBuffer, commnadsOffset, numCommands, DRAW_COMMAND_SIZE );
    m_indirecCommandsTail = m_indirecCommandsHead;
}
