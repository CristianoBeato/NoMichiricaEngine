
#pragma once

class crCommon
{
public:
    crCommon* Get( void );
    crCommon( void );
    ~crCommon( void );

    virtual void StartUp( void ) = 0;
    virtual void ShutDown( void ) = 0;
};
