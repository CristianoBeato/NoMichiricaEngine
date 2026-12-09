
#pragma once

/// @brief Base buffer class
class crVkBuffer
{
public:
    
    virtual ~crVkBuffer( void );

    const VkBuffer  GetBuffer( void ) const { return nullptr; }
    operator VkBuffer( void ) const { return nullptr; }

};

typedef crVkBuffer* crVkBufferp;
