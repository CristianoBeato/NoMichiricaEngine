
#pragma once

#include "Renderer/Resource.hpp"

/// @brief Texture properties size 
///
struct dimensions_t
{
    uint16_t    levels = 0;
    uint16_t    layers = 0;
    uint32_t    width = 0;
    uint32_t    heigth = 0;
    uint32_t    depth = 0;
};

/// @brief texture state 
struct state_t 
{
    uint32_t                family;
    VkImageLayout           layout;
    VkPipelineStageFlags2   stage;
    VkAccessFlags2          access;

    bool operator==( const state_t & r ) const
    {
        return ( family == r.family ) && ( layout == r.layout ) && ( stage == r.stage ) && ( access == r.access );
    }

    bool operator==( const state_t & r )
    {
        return ( family == r.family ) && ( layout == r.layout ) && ( stage == r.stage ) && ( access == r.access );
    }
};

/*
============================================
crTextureResouce
============================================
*/
class crTextureResouce : public crResource
{
public:
    crTextureResouce( void );
    ~crTextureResouce( void );

    void                            SetState( const crCommandBufferp in_commandBuffer, const state_t in_state );
    inline dimensions_t             Dimensions( void ) const { return m_dimensions; }
    inline TextureHandle_t          GetHandle( void ) const { return m_handle; }
    inline const VkImage            Image( void ) const { return m_image; }
    inline const VkImageView        View( void ) const { return m_imageView; }
    inline const state_t            State( void ) const { return m_state; }  
    inline const VkImageAspectFlags Aspect( void ) const { return m_aspect; }  
    inline operator VkImage( void ) const { return m_image; }
    inline operator VkImageView( void ) const { return m_imageView; }
    
    inline void                 SetType( const TextureType_t in_type )
    {
        // TODO:
    }

    inline void                 SetFormat( const TextureFormat_t in_format )
    {
        // TODO:
    }

    inline TextureType_t    Type( void ) const 
    {
        uint8_t types = ( m_properties & 0xF ); // just get 4 first bits
        return static_cast<TextureType_t>( types );
    }

    inline TextureFormat_t  Format( void ) 
    { 
        uint8_t formats = ( m_properties & 0xFF ) << 4; // just get bit under 
        return static_cast<TextureFormat_t>( formats );
    }

protected:
    //bool                        Create( const VkImage in_image, const crInternalFormat in_format, const VkImageViewType in_viewType );
    bool                            Create( const TextureType_t in_type, const dimensions_t in_dimensions, const TextureFormat_t in_format );
    void                            Destroy( void );
    bool                            Allocate( const crMemoryPoolp in_bufferPool );
    void                            Release( void );
    

private:
    uint32_t                m_properties;
    TextureHandle_t         m_handle;
    dimensions_t            m_dimensions;
    state_t                 m_state;
    crString                m_filePath;
    /// GPU Real Resources, alloced wen STATE == LOADD
    // Recursos reais do Vulkan (só alocados quando state == Loaded)
    VkMemoryRequirements    m_memoryRequirements;
    VkImageAspectFlags      m_aspect;
    VkImage                 m_image;
    VkImageView             m_imageView;
};
