
#pragma once 

#include "Renderer.hpp"
#include "Vulkan/Core.hpp"
#include "Resource.hpp"
#include "TextureManager.hpp"
#include "MaterialManager.hpp"
#include "ModelManager.hpp"
#include "World/RenderWorld.hpp"
#include "BackEnd/BackEnd.hpp"

class crRendererLocal : public crRenderer
{
public:
    crRendererLocal( void );
    ~crRendererLocal( void );
    
    virtual void StartUp( void ) override;
    virtual void ShutDown( void ) override;

    // Frame Life time 
    
    /// @brief Singal render thread tha we done the game logic, and ready for 
    /// register the render commands 
    virtual void BeginFrame( void ) override;
    
    /// @brief register render word commands
    virtual void RenderWorld( void ) override;

    /// @brief Wait for render thread end register render commands, before init a new
    /// game frame
    virtual void EndFrame( void ) override;

    // Factory methods (retornam ponteiros para as interfaces globais)
    virtual crLight*        CreateLight( ) = 0;
    virtual crGeometry*     CreateGeometry( const crString& in_model ) = 0;    
    virtual crProbe*        CreateProbe( const crString& in_probe ) = 0;
    virtual crProbeVolume*  CreateProbeVolume( const crString& in_volume ) = 0;

private:

};
