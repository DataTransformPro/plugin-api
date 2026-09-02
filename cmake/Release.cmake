# Runs at `cmake --build --target release` time (not CMake configure time),
# so a version bumped in VERSION is picked up without re-running cmake first.
# Expects GIT_EXECUTABLE and SOURCE_DIR to be passed in via -D.

file(STRINGS "${SOURCE_DIR}/VERSION" RELEASE_VERSION LIMIT_COUNT 1)

execute_process(
        COMMAND ${GIT_EXECUTABLE} add -A
        WORKING_DIRECTORY ${SOURCE_DIR}
        COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
        COMMAND ${GIT_EXECUTABLE} diff --cached --quiet
        WORKING_DIRECTORY ${SOURCE_DIR}
        RESULT_VARIABLE GIT_HAS_STAGED_CHANGES
)
if(GIT_HAS_STAGED_CHANGES)
    execute_process(
            COMMAND ${GIT_EXECUTABLE} commit -m "Release ${RELEASE_VERSION}"
            WORKING_DIRECTORY ${SOURCE_DIR}
            COMMAND_ERROR_IS_FATAL ANY
    )
else()
    message(STATUS "No changes to commit for release ${RELEASE_VERSION}")
endif()
execute_process(
        COMMAND ${GIT_EXECUTABLE} tag ${RELEASE_VERSION}
        WORKING_DIRECTORY ${SOURCE_DIR}
        COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
        COMMAND ${GIT_EXECUTABLE} push
        WORKING_DIRECTORY ${SOURCE_DIR}
        COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
        COMMAND ${GIT_EXECUTABLE} push origin ${RELEASE_VERSION}
        WORKING_DIRECTORY ${SOURCE_DIR}
        COMMAND_ERROR_IS_FATAL ANY
)

message(STATUS "Released ${RELEASE_VERSION}")
