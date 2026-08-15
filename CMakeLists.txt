cmake_minimum_required(VERSION 4.2)
project(plugin_api)

set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 COMPONENTS
        Core
        REQUIRED)


add_library(plugin_api INTERFACE
        src/dtp/PluginVersion.h
        src/dtp/PluginInterface.h
        src/dtp/KernelDensityPluginInterface.h
        src/dtp/WidgetPluginInterface.h
        src/dtp/model/FileReport.h
)

target_include_directories(plugin_api INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(plugin_api INTERFACE
        Qt::Core
)

# Release tagging: bump the version in the VERSION file, then run
#   cmake --build <build-dir> --target release
# to commit the pending changes, tag, and push, without running git by hand.
# VERSION is re-read inside cmake/Release.cmake at build time, not here, so a
# bump doesn't require reconfiguring first.
find_package(Git REQUIRED)

add_custom_target(release
        COMMAND ${CMAKE_COMMAND}
                -DGIT_EXECUTABLE=${GIT_EXECUTABLE}
                -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
                -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Release.cmake
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Committing, tagging, and pushing release (from VERSION) to origin"
        VERBATIM
)

