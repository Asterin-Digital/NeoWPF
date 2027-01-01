cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE BOOL
    "Export compile_commands.json for tooling such as NeoLint")

project(NeoPM LANGUAGES CXX)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/NeoPMResources.cmake")

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/NeoPMSources.cmake")

add_executable(NeoPM ${NEOPM_SOURCES}
    ${NEOPM_HEADERS}
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

if(BUILD_TESTING)
    add_test(
        NAME NeoPM.Cli.Help
        COMMAND "${CMAKE_COMMAND}"
            "-DNEOPM_EXECUTABLE=$<TARGET_FILE:NeoPM>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/Automated/Help.cmake"
    )
    add_test(
        NAME NeoPM.Resources.Templates
        COMMAND "${CMAKE_COMMAND}"
            "-DNEOPM_RESOURCE_DIRECTORY=${NEOPM_RESOURCE_DIRECTORY}"
            "-DNEOPM_TEMPLATE_HEADER=${NEOPM_TEMPLATE_HEADER}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/Automated/Templates.cmake"
    )
endif()
