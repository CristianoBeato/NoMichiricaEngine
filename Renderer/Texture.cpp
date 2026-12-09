
#include "RendererLocal.hpp"
#include "Texture.hpp"

static VkImageType k_IMAGE_TYPE_TABLE[TEXTURE_TYPE_COUNT] = 
{
    VK_IMAGE_TYPE_MAX_ENUM, // IMAGE_NONE ( VK_IMAGE_TYPE_MAX_ENUM Will cause a error )
    VK_IMAGE_TYPE_1D,       // IMAGE_1D
    VK_IMAGE_TYPE_2D,       // IMAGE_2D
    VK_IMAGE_TYPE_3D,       // IMAGE_3D
    VK_IMAGE_TYPE_3D,       // IMAGE_CUBEMAP
};

static inline VkImageAspectFlags GetAspect( const VkFormat fmt )
{
    switch (fmt)
    {
    case VK_FORMAT_D24_UNORM_S8_UINT:
    case VK_FORMAT_D32_SFLOAT_S8_UINT:
        return VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;

    case VK_FORMAT_D16_UNORM:
    case VK_FORMAT_D32_SFLOAT:
        return VK_IMAGE_ASPECT_DEPTH_BIT;

    default:
        return VK_IMAGE_ASPECT_COLOR_BIT;
    }
}

crTextureResouce::crTextureResouce( void ) : 
    m_properties( 0 ),
    m_handle( TEXTURE_INVALID_HANDLE ),
    m_image( nullptr ),
    m_imageView( nullptr )
{
}

crTextureResouce::~crTextureResouce( void )
{
}

bool crTextureResouce::Create(const TextureType_t in_type, const dimensions_t in_dimensions, const crInternalFormat in_format)
{    
    crList<uint32_t>    queues;
    VkResult result = VK_SUCCESS;
    VkFormat format = in_format;
    VkMemoryRequirements        req;
    VkImageCreateInfo           imageCI{};
    VkMemoryAllocateInfo        memoryAllocateInfo{};
    VkImageSubresourceRange     imageSubresource{};
    VkImageViewCreateInfo       imageViewCI{};
    auto device = crVulkanContext::Get()->GetRenderDevice();

    m_dimensions = in_dimensions;
    SetType( in_type );
    SetFormat( in_format );

    ///
    ///
    ///
    imageCI.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageCI.pNext = nullptr;
    imageCI.flags = 0;
    imageCI.imageType = VK_IMAGE_TYPE_1D;
    imageCI.format = format;
    imageCI.extent = { in_dimensions.width, in_dimensions.heigth, in_dimensions.depth };
    imageCI.mipLevels = in_dimensions.levels;
    imageCI.arrayLayers = in_dimensions.layers;
    imageCI.samples = VK_SAMPLE_COUNT_1_BIT; //TODO:
    imageCI.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageCI.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    imageCI.sharingMode = VK_SHARING_MODE_CONCURRENT; // can be used for graphic and compute queues
    imageCI.queueFamilyIndexCount = queues.Num();
    imageCI.pQueueFamilyIndices = queues.Ptr();
    imageCI.initialLayout = m_state.layout;
    imageCI.imageType = k_IMAGE_TYPE_TABLE[in_type];
    
    result = vkCreateImage( *device, &imageCI, k_allocationCallbacks, &m_image );
    if ( result != VK_SUCCESS )
    {
        //Error( "vkCreateImage error %s\n", VulkanErrorString( result ).c_str() );
        return false;
    };

    // get the image memory requirements
    vkGetImageMemoryRequirements( *device, m_image, &m_memoryRequirements );
    
    /// Create image view
    imageSubresource.levelCount = in_dimensions.levels;
    imageSubresource.layerCount = in_dimensions.layers;
    imageSubresource.baseMipLevel = 0;
    imageSubresource.baseArrayLayer = 0;
    imageSubresource.aspectMask = GetAspect( format );

    imageViewCI.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    imageViewCI.pNext = nullptr;
    imageViewCI.flags = 0;
    imageViewCI.image = m_image;
    imageViewCI.viewType = VK_IMAGE_VIEW_TYPE_1D;
    imageViewCI.format = format;
    imageViewCI.subresourceRange = imageSubresource;
    //imageViewCI.components = ;

    switch ( in_type )
    {
    case TEXTURE_1D:
        imageViewCI.viewType = ( in_dimensions.layers > 1 ) ? VK_IMAGE_VIEW_TYPE_1D_ARRAY : VK_IMAGE_VIEW_TYPE_1D;
        break;
    case TEXTURE_2D:
        imageViewCI.viewType = ( in_dimensions.layers > 1 ) ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
        break;
    case TEXTURE_3D:
        imageViewCI.viewType = VK_IMAGE_VIEW_TYPE_3D;
        break;
    case TEXTURE_CUBEMAP:
        imageViewCI.viewType = ( in_dimensions.layers > 1 ) ? VK_IMAGE_VIEW_TYPE_CUBE_ARRAY : VK_IMAGE_VIEW_TYPE_CUBE;
        break;    
    default:
        // idLib::Error( "INVALID IMAGE TYPE %i\n", m_type );
        break;
    }

    result = vkCreateImageView( *device, &imageViewCI, k_allocationCallbacks, &m_imageView );
    if ( result != VK_SUCCESS )
    {
        // idLib::Error( "vkCreateImageView error %s\n", VulkanErrorString( result ).c_str() );
        return false;
    };

    m_dimensions = in_dimensions;
    return true;
}

void crTextureResouce::Destroy(void)
{
}

bool crTextureResouce::Allocate(const crMemoryPoolp in_bufferPool)
{
    return false;
}

void crTextureResouce::Release(void)
{
}

void crTextureResouce::SetState(const crCommandBufferp in_commandBuffer, const state_t in_state)
{
    /// no changes available
    if ( in_state == m_state )
        return;

    /// update whole image
    VkImageSubresourceRange subresourceRange{};
    subresourceRange.aspectMask = m_aspect;
    subresourceRange.baseMipLevel = 0;
    subresourceRange.levelCount = m_dimensions.levels;
    subresourceRange.baseArrayLayer = 0;
    subresourceRange.layerCount = m_dimensions.layers;

    VkImageMemoryBarrier2 imageMemoryBarriers{};
    imageMemoryBarriers.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
    imageMemoryBarriers.pNext = nullptr;
    imageMemoryBarriers.srcStageMask = m_state.stage;
    imageMemoryBarriers.srcAccessMask = m_state.access;
    imageMemoryBarriers.dstStageMask = in_state.stage;
    imageMemoryBarriers.dstAccessMask = in_state.access;
    imageMemoryBarriers.oldLayout = m_state.layout;
    imageMemoryBarriers.newLayout = in_state.layout;
    imageMemoryBarriers.srcQueueFamilyIndex = m_state.family;
    imageMemoryBarriers.dstQueueFamilyIndex = in_state.family;
    imageMemoryBarriers.image = m_image;
    imageMemoryBarriers.subresourceRange = subresourceRange;

    // insert a state transition to destination
    VkDependencyInfo dependencyInfo{};
    dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
    dependencyInfo.pNext = nullptr;
    dependencyInfo.dependencyFlags = 0;
    dependencyInfo.memoryBarrierCount = 0;
    dependencyInfo.pMemoryBarriers = nullptr;
    dependencyInfo.bufferMemoryBarrierCount = 0;
    dependencyInfo.pBufferMemoryBarriers = nullptr;
    dependencyInfo.imageMemoryBarrierCount = 1;
    dependencyInfo.pImageMemoryBarriers = &imageMemoryBarriers;
    vkCmdPipelineBarrier2( *in_commandBuffer, &dependencyInfo );

    m_state = in_state;
}