
#pragma once

#include <cstdarg>

enum
{
    ERROR_RENDERER = 3,
    ERROR_RENDERER_VULKAN,
    ERROR_SOUND
};

class crCommon
{
public:
    static crCommon* Get( void );
    crCommon( void );
    ~crCommon( void );

    /// @brief Initialize engine core
    virtual void StartUp( void ) = 0;

    /// @brief Finalize common engin core
    virtual void ShutDown( void ) = 0;

    /// @brief 
    virtual void Frame( void ) = 0;

    /// @brief Common internal virtual debug printing
    /// @param in_format format input string string 
    /// @param in_args variable inputs 
    virtual void VPrintf( const char* in_format, va_list in_args ) = 0;

    /// @brief Common internal virtual debug printing
    /// @param in_format format input string string 
    /// @param in_args variable inputs 
    virtual void VDPrintf( const char* in_format, va_list in_args ) = 0;

    /// @brief Common internal virtual error printing
    /// @param in_code error code
    /// @param in_format format input string string 
    /// @param in_args variable inputs 
    virtual void VError( const int in_code, const char* in_format, va_list in_args ) = 0;

    /// @brief Global common output printing
    /// @param in_string input base string
    /// @param input variables 
    inline static void Printf( const char *in_string, ...);

    /// @brief Global Debug ouput printing
    /// @param in_string input base string
    /// @param input variables 
    static inline void DPrintf( const char *in_string, ...);

    /// @brief Global non critical error faut output printing. 
    /// @param in_string 
    /// @param  
    static inline void Warning( const char *in_string, ...);

    /// @brief Global output Error message
    /// @param in_code error code number
    /// @param in_string input base string
    /// @param input variables 
    static inline void Error( const int in_code, const char *in_string, ...);
};

void crCommon::Printf( const char *in_string, ... )
{
    va_list		argptr;
    va_start (argptr,in_string );
 	crCommon::Get()->VPrintf( in_string, argptr );
	va_end (argptr);
}

void crCommon::DPrintf ( const char *in_string, ...)
{
    va_list		argptr;
    va_start (argptr, in_string );
 	crCommon::Get()->VDPrintf( in_string, argptr );
	va_end (argptr);
}

void crCommon::Error( const int in_code, const char *in_string, ...)
{
    va_list		argptr;
    va_start (argptr, in_string );
 	crCommon::Get()->VDPrintf( in_string, argptr );
	va_end (argptr);
}