## Renderer 
## Render engine logic
## Render.lib

set( RENDERER_SOURCE 
    ${CMAKE_CURRENT_SOURCE_DIR}/Resource.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MaterialManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MaterialManager.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ModelManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ModelManager.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/TextureManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/TextureManager.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RendererLocal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RendererLocal.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Renderer.hpp
    )

set( RENDER_WORLD_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/World/Geometry.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/World/Geometry.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/World/Light.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/World/Light.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/World/RenderWorld.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/World/RenderWorld.cpp
    )

set( RENDER_VULKAN_SOURCES 
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/CommandBuffer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/CommandBuffer.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/CommandQueue.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/CommandQueue.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Context.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Context.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Core.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Core.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Device.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Device.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Memory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Memory.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/SyncsPrimitives.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/SyncsPrimitives.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Utils.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Vulkan/Utils.hpp
    )

set( RENDERER_COMMON_SOURCES 
    ${RENDERER_SOURCE}
    ${RENDER_WORLD_SOURCES}
    ${RENDER_VULKAN_SOURCES}
    )

#set the library souce
add_library( Renderer SHARED ${RENDERER_COMMON_SOURCES} ) 

#set the openGL Renderer specific definitions
target_compile_definitions( Renderer PRIVATE __VK_RENDERER__ ) 

#set the sound root dir as include
target_include_directories( Renderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ) 

# set the precompiled header
target_precompile_headers( Renderer 
	PUBLIC
        ${CMAKE_SOURCE_DIR}/Common/Includes.hpp
        ${CMAKE_SOURCE_DIR}/Common/Libs.hpp
        ${CMAKE_SOURCE_DIR}/Common/Common.hpp
        ${CMAKE_SOURCE_DIR}/Renderer/Renderer.hpp
	PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/RendererLocal.hpp
	) 