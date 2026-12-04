
#pragma once

typedef class crVulkanContext* crVulkanContextp;

class crVulkanContext
{
public:
    static crVulkanContextp Get( void );

    crVulkanContext( void );
    ~crVulkanContext( void );
    
private:

};
