cmake_minimum_required(VERSION 3.14)
project(LmaoPlugin LANGUAGES CXX)

if(DEFINED ENV{LOGOS_MODULE_BUILDER_ROOT})
    include($ENV{LOGOS_MODULE_BUILDER_ROOT}/cmake/LogosModule.cmake)
else()
    message(FATAL_ERROR "LogosModule.cmake not found. Set LOGOS_MODULE_BUILDER_ROOT.")
endif()

logos_module(
    NAME lmao_module
    SOURCES
        src/lmao_module_interface.h
        src/lmao_module_plugin.h
        src/lmao_module_plugin.cpp
        src/agent_list_model.h
        src/agent_list_model.cpp
        qml/qml.qrc
)

# Link the vendored lmao-ffi library
add_library(lmao_ffi SHARED IMPORTED)
set_target_properties(lmao_ffi PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/lib/liblmao_ffi.so"
    IMPORTED_NO_SONAME TRUE
)
target_link_libraries(lmao_module_module_plugin PRIVATE lmao_ffi)
