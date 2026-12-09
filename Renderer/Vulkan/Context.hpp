
#pragma once

typedef class crVkContext* crVkContextp;

inline constexpr uint32_t INVALID_DEVICE_ID = 0XFFFFFFFF;

class crVkContext
{
public:
    static crVkContextp Get( void );

    crVkContext( void );
    ~crVkContext( void );

    void    Create( void );
    void    Destroy( void );

    inline VkSurfaceKHR     GetSurface( void ) const { return m_surface; }

    inline crVkDevicep     GetRenderDevice( void ) const 
    {
        assert( ( m_activeDevice < m_numDevices ) && m_activeDevice != INVALID_DEVICE_ID );
        return m_devices[m_activeDevice]; 
    }

    
private:
    uint32_t            m_numDevices;
    uint32_t            m_activeDevice;
    VkSurfaceKHR        m_surface;
    crList<crVkDevice>  m_devices;

};
