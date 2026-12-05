
#pragma once
#include "Common.hpp"

class crCommonLocal : public crCommon
{
public:
    crCommonLocal( void );
    ~crCommonLocal( void );

    /// @brief Initialize engine core
    virtual void StartUp( void );

    /// @brief Finalize common engin core
    virtual void ShutDown( void );

    /// @brief 
    virtual void Frame( void );

    /// @brief Common internal virtual debug printing
    /// @param in_format format input string string 
    /// @param in_args variable inputs 
    virtual void VPrintf( const char* in_format, va_list in_args );

    /// @brief Common internal virtual debug printing
    /// @param in_format format input string string 
    /// @param in_args variable inputs 
    virtual void VDPrintf( const char* in_format, va_list in_args );

    /// @brief Common internal virtual error printing
    /// @param in_code error code
    /// @param in_format format input string string 
    /// @param in_args variable inputs 
    virtual void VError( const int in_code, const char* in_format, va_list in_args );

private:

};

