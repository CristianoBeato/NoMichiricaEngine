
#pragma once

#include <atomic>

class crResource
{
public:
    enum State_t : uint8_t
    {
        INVALID = 0,    // Free resource
        UNLOADED,   // Only metadada not loaded
        LOADING,    // Reading form files
        LOADED      // Loaded on vram
    };

    enum Flags_t : uint32_t 
    {
        CONSTANT = 1,  /// We never release the resource till engine end
    };

    crResource( void ) : m_istances( 0 ), m_flags( 0 )
    {}

    ~crResource( void )
    {
        auto current_state = State();
        assert( current_state != INVALID && "Try to destroy unreleased resource!"); 
    }
    
    inline void        IncrementInstance( void )
    {
        m_istances.fetch_add(1, std::memory_order_relaxed );
    }

    inline void        DecrementInstance( void )
    {
        uint32_t reference = m_istances.fetch_sub(1, std::memory_order_release );
        
        /// Never release constant resources
        if( GetFlag( CONSTANT ) )
            return;

        // We can dealloc resource
        if ( reference == 1 )
            NotifyOrphan();   
    }

    inline uint32_t     Instances( void ) const
    {
        return m_istances.load();    
    }

    inline void     SetFlags( const Flags_t in_flags, const bool in_set )
    {
        const uint32_t shift = static_cast<uint32_t>( in_flags ) + 4;
        m_flags = ( m_flags & ~( 1u << shift ) ) | ( static_cast<uint32_t>( in_set ) << shift );
    }

    inline bool GetFlag( const Flags_t in_flag ) const
    {
        const uint32_t bit = 1u << ( static_cast<uint32_t>( in_flag ) + 4 );
        return ( m_flags & bit ) != 0u;
    }

    inline void     SetState( const State_t in_state )
    {
        /// pack state in the 
        m_flags |= ( static_cast<uint32_t>( in_state ) & 0xF );
    }

    inline State_t     State( void ) const 
    {
        return static_cast<State_t>( m_flags & 0xF );
    }

    /// @brief Upload resource content
    virtual void    Load( void ) {}

    /// @brief Prepare resour
    virtual void    Unload( void ) {}
    virtual void    NotifyOrphan( void ) {}

    protected:
        uint32_t                m_flags;
        std::atomic<uint32_t>   m_istances;
};