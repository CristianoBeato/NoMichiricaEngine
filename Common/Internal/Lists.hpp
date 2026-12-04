
#pragma once

/// @brief A linear (vector) dynamic list of elements 
/// @tparam __type__ 
template< typename __type__>
class crList
{
public:
    using pointer           = __type__*;
    using const_pointer     = const __type__*;
    using reference         = __type__&;
    using const_reference   = const __type__&;

    crList( void );
    ~crList( void );

    /// @brief Resize the list to number of elements
    /// @param in_count number of elements in the list
    void    Resize( const uint32_t in_count );

    /// @brief Reserve memory to a number of elements, but don't reserve indexes
    /// @param in_count number of elements to reserve memory
    void    Reserve( const uint32_t in_count );

    /// @brief return a element by the given index
    /// @param in_index index of the element in the list
    /// @return a element from the list 
    inline const_reference operator[]( int in_index ) const 
    { 
        assert( in_index > -1 && < m_count );
        return m_data[in_index]; 
    }

    /// @brief return a element by the given index
    /// @param in_index index of the element in the list
    /// @return a element from the list 
    inline reference operator[]( int in_index ) 
    { 
        assert( in_index > -1 && < m_count );
        return m_data[in_index]; 
    }

private:
    uint32_t    m_count; // number of elements in the array
    size_t      m_allocated; // used elements in the array
    pointer     m_data;
};

template< typename __type__>
crList<__type__>::crList(/* args */)
{
}

template< typename __type__>
crList<__type__>::~crList( void )
{
}
