# add_mod(): call from <Mod>/CMakeLists.txt. The folder name is the mod and DLL name.
# Sources: src/*.cpp. Logic tests: tests/*Test.cpp (no engine there).
function(add_mod)
    get_filename_component(mod "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
    file(STRINGS VERSION version LIMIT_COUNT 1)

    file(GLOB sources CONFIGURE_DEPENDS src/*.cpp src/*.h)
    add_library(${mod} SHARED ${sources})
    target_link_libraries(${mod} PRIVATE gothic_api union_api_lib)
    target_compile_definitions(${mod} PRIVATE MOD_VERSION="${version}")

    file(GLOB tests CONFIGURE_DEPENDS tests/*Test.cpp)
    if(NOT tests)
        message(FATAL_ERROR "${mod}: a mod needs at least one tests/*Test.cpp")
    endif()
    foreach(test ${tests})
        get_filename_component(name "${test}" NAME_WE)
        add_executable(${mod}_${name} ${test})
        add_test(NAME ${mod}.${name} COMMAND ${mod}_${name})
    endforeach()

    # the DLL must load in a foreign process without crashing or missing imports
    add_dependencies(${mod} LoadTest)
    add_test(NAME ${mod}.Load COMMAND LoadTest $<TARGET_FILE:${mod}>)
endfunction()
