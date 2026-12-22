cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE BOOL
    "Export compile_commands.json for tooling such as NeoLint")

project(NeoPM LANGUAGES CXX)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/NeoPMSources.cmake")

add_executable(NeoPM ${NEOPM_SOURCES}
    ${NEOPM_HEADERS}
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
