cmake_minimum_required(VERSION 4.2)
project(plugin_api)

set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 COMPONENTS
        Core
        REQUIRED)


add_library(plugin_api INTERFACE
        src/model/PluginVersion.h
        src/interface/PluginInterface.h
        src/interface/KernelDensityPluginInterface.h
        src/interface/WidgetPluginInterface.h
)

target_include_directories(plugin_api INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(plugin_api INTERFACE
        Qt::Core
)

