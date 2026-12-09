
#pragma once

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
    void    RenderView();

private:
    crVkCommandBufferp      m_renderCommandBuffer;
    crVkFencep              m_renderDone;
    crVkSemaphorep          m_imageAvailable;
    crVkSemaphorep          m_frameAvailable;
    crvkSwapChainp          m_swapChain;

};

