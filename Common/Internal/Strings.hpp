
#pragma once

/// @brief  Basic engine ANSI string
class crString
{
public:
    crString( void );
    ~crString( void );

    inline operator const char*( void ) const { return m_string; }

private:
    size_t      m_legenth;
    size_t      m_allocated;
    const char* m_string;
};

class crStringsU8
{
public:
    crStringsU8( void );
    ~crStringsU8( void );

    inline operator const char8_t*( void ) const { return m_string; }

private:
    size_t      m_legenth;
    size_t      m_allocated;
    char8_t*    m_string;
};
