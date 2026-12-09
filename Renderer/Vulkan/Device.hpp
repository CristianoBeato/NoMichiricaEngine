
#pragma once 

typedef class crVkCommandQueue* crVkCommandQueuep;

class crVkDevice
{
public:
    crVkDevice( void );
    ~crVkDevice( void );

     /// @brief Create the logic device
    /// @param in_layers the layer to be enabled
    /// @param in_numLayers layer names count
    /// @param in_enabledExtensions device extensions to be enable
    /// @param in_numExtensions 
    /// @return true on success
    bool				        Create( const char** in_layers, const uint32_t in_numLayers, const char** in_enabledExtensions, const uint32_t in_numExtensions ) override;
	void				        Destroy( void ) override;
	const char*                 Name( void ) const override;
	const properties_t	        Properties( void ) const override;
    const int32_t               Score( void ) const override;

    /// @brief Allocate a memory page to be used by structures with the same configuration.
    crMemoryPoolp               Alloc( const size_t in_Size, const size_t in_Alignament, const uint32_t in_Filter, const VkMemoryPropertyFlags in_Properties );
    
    /// @brief Releasse a memory block
    void                        Free( crMemoryPoolp in_Pool );
    
    /// @brief check for extension if available in the device 
    /// @return 
    const bool                  ExtensionAvailable( const char* in_Name ) const;
    const bool                  SupportedPresentMode( const VkPresentModeKHR in_Mode ) const;
    const bool                  SupportedFormat( const VkSurfaceFormatKHR in_Format ) const;
    const bool                  FormatIsFilterable(const VkFormat in_Format, const VkImageTiling in_Tiling ) const;
    const bool                  SupportedDepthFormat( const VkFormat in_DepthFormat ) const;
    const bool                  SupportedDepthStencilFormat( const VkFormat in_DepthStencilFormat ) const;

    /// Device ID Mask
    inline uint32_t          Mask( void ) const { return m_id + 1; }

    inline crVkCommandQueuep GraphicQueue( void ) const { return m_graphicQueue; }
    inline crVkCommandQueuep PresentQueue( void ) const { return m_presentQueue; }

    /// @brief access to the logic device handle.
    inline VkDevice            GetLogic( void ) const { return m_logic; }
    
    /// @brief access to the physic device handle. 
    inline VkPhysicalDevice    GetPhysic( void ) const { return m_physic; }

    inline operator VkDevice( void ) const { return m_logic; }
    inline operator VkPhysicalDevice( void ) const { return m_physic; }

private:
    uint32_t            m_id;
    VkDevice            m_logic;
    VkPhysicalDevice    m_physic;
    crVkCommandQueuep   m_graphicQueue;
    crVkCommandQueuep   m_presentQueue;
};

typedef crVkDevice* crVkDevicep;
