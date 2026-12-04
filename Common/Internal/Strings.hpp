
#pragma once

/// @brief  Basic engine ANSI string
class String
{
public:
    String( void );
    ~String( void );

    inline operator const char*( void ) const { return m_string; }

private:
    size_t      m_legenth;
    size_t      m_allocated;
    const char* m_string;
};

class StringsU8
{
public:
    StringsU8( void );
    ~StringsU8( void );

    inline operator const char8_t*( void ) const { return m_string; }

private:
    size_t      m_legenth;
    size_t      m_allocated;
    char8_t*    m_string;
};
