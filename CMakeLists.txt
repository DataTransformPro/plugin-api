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

# Release tagging: bump the version in the VERSION file, then run
#   cmake --build <build-dir> --target release
# to commit the pending changes and tag them, without running git by hand.
find_package(Git REQUIRED)

file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" PLUGIN_API_VERSION LIMIT_COUNT 1)

add_custom_target(release
        COMMAND ${GIT_EXECUTABLE} add -A
        COMMAND ${GIT_EXECUTABLE} commit -m "Release ${PLUGIN_API_VERSION}"
        COMMAND ${GIT_EXECUTABLE} tag ${PLUGIN_API_VERSION}
        COMMAND ${GIT_EXECUTABLE} tag push
        COMMAND ${GIT_EXECUTABLE} push origin ${PLUGIN_API_VERSION}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Committing, tagging, and pushing release ${PLUGIN_API_VERSION} (from VERSION) to origin"
        VERBATIM
)

