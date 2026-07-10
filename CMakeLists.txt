cmake_minimum_required(VERSION 4.2)
project(plugin_api)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 COMPONENTS
        Core
        REQUIRED)


add_library(plugin_api SHARED
        src/interface/PluginVersion.h
        src/interface/PluginInterface.h
        src/model/LicenseHolder.cpp
        src/model/LicenseHolder.h)


target_link_libraries(plugin_api
        Qt::Core
)

add_custom_command(TARGET plugin_api POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:plugin_api>
        ${CMAKE_SOURCE_DIR}/plugin/$<TARGET_FILE_NAME:plugin_api>
)