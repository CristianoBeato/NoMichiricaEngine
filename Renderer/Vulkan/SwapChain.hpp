
#pragma once

typedef class crVkCommandQueue* crVkCommandQueuep;
typedef class crVkDevice*       crVkDevicep;
typedef class crVkImage*        crVkImagep;
typedef class crVkSemaphore*    crVkSemaphorep;

class crvkSwapChain
{
public:
    crvkSwapChain( void );
    ~crvkSwapChain( void );

    bool                            Create( const uint32_t in_Width, const uint32_t in_Height, const uint32_t in_Buffers, const bool in_Recreate );
    void                            Destroy( void );
    void                            AcquireImage( const crVkSemaphorep in_ImageAvailable );
    void                            Present( const crVkSemaphorep in_RenderDone );
    inline crVkImagep               Image( void ) const { return const_cast<crVkImagep>( &m_presentImages[m_currentImage] ); }

private:
    uint32_t                                        m_width;
    uint32_t                                        m_height;
    uint32_t                                        m_currentImage;
    crVkCommandQueuep                               m_presentQueue;
    crVkCommandQueuep                               m_graphicQueue;
    crVkDevicep                                     m_device;
    VkSwapchainKHR                                  m_swapchain;
    crList<VkRenderingAttachmentInfo>               m_colorAttachments;
    crList<VkImage>                                 m_imagesArray;
    crList<crTexture>                               m_presentImages;

    VkSurfaceFormatKHR GetPresentFormat( uint32_t in_format );
};

typedef crvkSwapChain* crvkSwapChainp;