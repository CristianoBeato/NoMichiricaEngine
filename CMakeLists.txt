##
##
##

cmake_minimum_required( VERSION 3.13 )

##
## Project Name
##
project( NoMixirica )

##
## Uses STD c++ 20
##
set( CMAKE_CXX_STANDARD 20 )
set( CMAKE_CXX_STANDARD_REQUIRED ON) # Garante que o padrão é suportado

# Defines where the executables will be generated (optional, but recommended).
set( CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Defines where the shared libraries (.so or .dll) will be generated.
set( CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Defines where static libraries (.a or .lib) will be generated.
set( CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

##
## External Libraries
##

## SDL3
find_package( SDL3 REQUIRED CONFIG )
include_directories( SDL3::Headers )

##
## -fPIC
##
set( CMAKE_POSITION_INDEPENDENT_CODE ON )

## Set engine source core
include_directories ( ${CMAKE_SOURCE_DIR} )

##
## Common
## engine common libraries
add_subdirectory( Common )

##
## Renderer 
## Render engine on Vulkan
add_subdirectory( Renderer )