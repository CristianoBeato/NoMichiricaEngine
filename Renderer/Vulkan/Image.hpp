
#pragma once 

class crVkImage
{
public:
    crVkImage( void );
    ~crVkImage( void );


private:
    VkImage     m_image;
    VkImageView m_view;
};

typedef crVkImage*  crVkImagep;