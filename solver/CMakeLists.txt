cmake_minimum_required(VERSION 3.20)

project(chessdash-level-solver)

set(CONFIG_TARGET_CONSOLE ON)
set(CONFIG_PROJECT_NO_CONFIG_H ON)

include(../.build-config.cmake)

include(${CONFIG_MANGL_CMAKE_DIR}/project_header.cmake)

include_directories(${CONFIG_APP_SRC_DIR})
#include_directories(${CONFIG_APP_SRC_DIR}/pentix)

set(src
    ${CMAKE_CURRENT_LIST_DIR}/chessdash_level_solver.cpp
)
list(APPEND main_SRC ${src})

include(${CONFIG_APP_CODE_DIR}/proj/sources.cmake)


include(${CONFIG_APEAL_CMAKE_DIR}/apeal_sources.cmake)
include(${CONFIG_COGNIT_CMAKE_DIR}/cognit_sources.cmake)
include(${CONFIG_MANGL_CMAKE_DIR}/mangl_sources.cmake)

include(${CONFIG_MANGL_CMAKE_DIR}/project_target.cmake)
