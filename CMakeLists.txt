cmake_minimum_required(VERSION 3.21)
project(EscEndDialog LANGUAGES C CXX)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Configure a Win32 MSVC build (-A Win32).")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(GOTHIC_API_G2A ON CACHE BOOL "" FORCE)

add_subdirectory(../deps/union-api union-api EXCLUDE_FROM_ALL)
add_subdirectory(../deps/gothic-api gothic-api EXCLUDE_FROM_ALL)

add_library(EscEndDialog SHARED src/EscEndDialog.cpp)
target_link_libraries(EscEndDialog PRIVATE gothic_api union_api_lib)

enable_testing()
add_executable(LogicTest tests/LogicTest.cpp)
add_test(NAME Logic COMMAND LogicTest)
