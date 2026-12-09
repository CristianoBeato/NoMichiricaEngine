
#pragma once

// triple buffered rendering TODO: use a CVAR
inline constexpr uint32_t MAX_SMP_FRAMES = 3;

class crRenderEntity
{
public:
    enum RenderEntityFlags : uint16_t
    {
        STATIC = 1u << 1;   // is static, don't moove on the word
        HIDEN = 1u << 2;  // not visibe ( don't renderer )
    };

    virtual crRenderEntity( void ) {}

    virtual void SetLocation( const crVector3& in_pos );
    virtual void SetLocation( const float in_x, const float in_y, const float in_z );
    inline void SetBounds(const crVector3& in_min, const crVector3& in_max)
    {
        m_bound = crBoundingBox3D( in_min, in_max );
    }

    /// @brief Set if are a static or dynamic object in the render world 
    inline void SetStatic( const bool in_static )
    {
        bool is_static = ( m_flags & STATIC );
        if( is_static && !in_static )
            m_flags &= ~STATIC; // set dynamic
        else if( !is_static && in_static )
            m_flags |= STATIC;
    }

    /// @brief Set visibe or hiden the entity
    /// @arg in_visiba true for visible, false for hiden
    inline void SetVisible( const bool in_visible )
    {
        bool is_hiden = ( m_flags & HIDEN ); 
        if( is_hiden && in_visible )
            m_flags &= ~HIDEN; // unhide the entity
        else if( !is_hiden && !in_visible )
            m_flags |= HIDEN; // hide it 

        // do nothing 
    }

    inline bool IsVisible( void ) const { return !( m_flags & HIDEN );  }
    inline bool IsStatic( void ) const { return ( m_flags & STATIC ); }

    virtual void Update( void ) = 0;

protected:
    uint16_t            m_flags;
    crBoundingBox3D     m_bound;
    crMatrix4           Matrix
};

enum class LightType : uint8_t
{
    DIRECTIONAL = 1 << 1,
    POINT       = 1 << 2,
    SPOT,       = 
    AREA,
    AMBIENT
};

enum class LightFlags : uint8_t
{}

class crLight : public crRenderEntity
{
public:
    virtual ~crLight( void ){};

    // Tipo e Propriedades Base
    inline void SetType( const LightType in_type ) 
    { 

        m_type = in_type; 
    }

    inline LightType GetType( void ) const { return m_type; };

    virtual void SetColor(const crVec3& color) = 0;
    virtual void SetIntensity(float intensity) = 0; // Lúmens, Candelas ou Lux
    virtual void SetCastShadows(const bool in_cast) = 0;

    // Point e Spot (Alcance e atenuação)
    virtual void SetRange( const in_float range) = 0;

    // Spot (Ângulos do cone em radianos ou graus)
    virtual void SetSpotAngles( const float in_innerConeAngle, const float in_outerConeAngle) = 0;

    // Area Light (Retangular ou Disco)
    virtual void SetAreaSize(const in_float width, const float in_height) = 0;
    virtual void SetTwoSided( const bool in_twoSided) = 0;

protected:
    uint16_t    m_properties;
    LightType   m_type;
    crVector4   m_colorIntencity;
};

class crProbe : public crRenderEntity
{
public:
    crProbe( void );



};

class crProbeVolume : public crRenderEntity
{
public:
    
};

class crGeometry : public crRenderEntity
{
public:

};

struct vid_mode_t
{
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t numBuffers = 0;
};

class crRenderer
{
public:
    static crRenderer*  Get( void );
    virtual ~crRenderer( void ) {}

    virtual void StartUp( void ) = 0;
    virtual void ShutDown( void ) = 0;

    // Frame Life time 
    
    /// @brief Singal render thread tha we done the game logic, and ready for 
    /// register the render commands 
    virtual void BeginFrame( void ) = 0;
    
    /// @brief register render word commands
    virtual void RenderWorld( void ) = 0;

    /// @brief Wait for render thread end register render commands, before init a new
    /// game frame
    virtual void EndFrame( void ) = 0;

    virtual vid_mode_t  CurrentMode( void ) const = 0;

    // Factory methods (retornam ponteiros para as interfaces globais)
    virtual crLight*        CreateLight( ) = 0;
    virtual crGeometry*     CreateGeometry( const crString& in_model ) = 0;    
    virtual crProbe*        CreateProbe( const crString& in_probe ) = 0;
    virtual crProbeVolume*  CreateProbeVolume( const crString& in_volume ) = 0;
};