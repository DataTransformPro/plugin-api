cmake_minimum_required(VERSION 4.2)
project(plugin_api)

set(CMAKE_CXX_STANDARD 20)

# Accept Qt 6.11.0 up to and including any 6.12.x ("<6.13" excludes 6.13.0+).
find_package(Qt6 6.11...<6.13 COMPONENTS
        Core
        Widgets
        REQUIRED)

set(PLUGIN_API_HEADERS
        src/dtp/Version.h
        src/dtp/model/PluginVersion.h
        src/dtp/PluginInterface.h
        src/dtp/KernelDensityPluginInterface.h
        src/dtp/WidgetPluginInterface.h
        src/dtp/model/FileReport.h
        src/dtp/model/ColumnReport.h
        src/dtp/ReportPluginInterface.h
        src/dtp/model/ScriptSpec.h
        src/dtp/model/ScriptLanguage.h
        src/dtp/ScriptPluginInterface.h
        src/dtp/model/PluginResult.h
)

add_library(plugin_api INTERFACE
        ${PLUGIN_API_HEADERS}
)

target_include_directories(plugin_api INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(plugin_api INTERFACE
        Qt::Widgets
)

# single source of truth for the interface version in every Q_DECLARE_INTERFACE IID
# (see InterfaceVersion.h). Unrelated to the VERSION file, which is this repo's release tag.
# It is passed to the compiler (and moc) of everything linking plugin_api, and cached so a
# plugin pulling plugin_api in via FetchContent can read it for its Q_PLUGIN_METADATA json
set(DTP_PLUGIN_VERSION "0.14.0" CACHE INTERNAL "plugin interface version")
target_compile_definitions(plugin_api INTERFACE DTP_PLUGIN_VERSION="${DTP_PLUGIN_VERSION}")

# plugin_api is header-only (INTERFACE), so nothing ever actually compiles
# these headers on their own. Generate one stub .cpp per header that just
# includes it, and compile those, so a header that's missing an #include (and
# only "works" today because whatever includes it happens to pull the
# dependency in first) fails here instead of in a plugin's build.
set(HEADER_CHECK_SOURCES "")
foreach(HEADER ${PLUGIN_API_HEADERS})
    file(RELATIVE_PATH HEADER_REL "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/${HEADER}")
    get_filename_component(HEADER_NAME ${HEADER} NAME_WE)
    set(STUB_SOURCE "${CMAKE_BINARY_DIR}/header_check/${HEADER_NAME}.cpp")
    file(WRITE "${STUB_SOURCE}" "#include \"${HEADER_REL}\"\n")
    list(APPEND HEADER_CHECK_SOURCES "${STUB_SOURCE}")
endforeach()

add_library(plugin_api_header_check OBJECT
        ${HEADER_CHECK_SOURCES}
)

target_link_libraries(plugin_api_header_check PRIVATE
        plugin_api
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

