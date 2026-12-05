## Common
## Common core engine systems 
## Common.lib

set( COMMON_SOURCE 
    ${CMAKE_CURRENT_SOURCE_DIR}/Includes.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Defines.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Libs.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Libs.hpp
    )

set( RENDER_WORLD_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Bounds.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Bounds.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Strings.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Strings.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Vectors.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Vectors.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Matrixes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Internal/Matrixes.hpp
    )

set( COMMON_SOURCES_CORE 
    ${COMMON_SOURCE}
    ${RENDER_WORLD_SOURCES}
    )

#set the library souce
add_library( Common SHARED ${COMMON_SOURCES_CORE} ) 

#set the common core divisor
target_compile_definitions( Common PRIVATE __ENGINE_COMMON__ ) 

#set the lib root dir as include
target_include_directories( Common PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ) 

# set the precompiled header
target_precompile_headers( Common 
	PUBLIC
        ${CMAKE_SOURCE_DIR}/Common/Includes.hpp
        ${CMAKE_SOURCE_DIR}/Common/Libs.hpp
        ${CMAKE_SOURCE_DIR}/Common/Common.hpp
        ${CMAKE_SOURCE_DIR}/Renderer/Renderer.hpp
	PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/CommonLocal.hpp
	) 