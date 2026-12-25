# All mods for The Chronicles of Myrtana: Archolos. A mod is a folder with mod/Version.h.
cmake_minimum_required(VERSION 3.21)
project(ArcholosMods LANGUAGES C CXX)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Configure a Win32 MSVC build (-A Win32).")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(GOTHIC_API_G2A ON CACHE BOOL "" FORCE)
# ogg and vorbis inside union-api still ask for CMake 2.8, which CMake 4 refuses
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

add_subdirectory(deps/union-api union-api EXCLUDE_FROM_ALL)
add_subdirectory(deps/gothic-api gothic-api EXCLUDE_FROM_ALL)

include(cmake/ModCommon.cmake)
enable_testing()
add_executable(LoadTest tools/LoadTest.cpp)

file(GLOB versions CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" */mod/Version.h)
foreach(version ${versions})
    string(REGEX REPLACE "/.*" "" mod "${version}")
    add_subdirectory(${mod})
endforeach()
