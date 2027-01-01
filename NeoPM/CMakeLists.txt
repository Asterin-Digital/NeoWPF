cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE BOOL
    "Export compile_commands.json for tooling such as NeoLint")

project(NeoPM LANGUAGES CXX)

include(FetchContent)

set(CMAKE_POLICY_DEFAULT_CMP0135 NEW)
FetchContent_Declare(
    winux
    GIT_REPOSITORY https://github.com/Past-Horizon/Winux.git
    GIT_TAG v1.8.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(winux)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/NeoPMResources.cmake")

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/NeoPMSources.cmake")

add_executable(NeoPM ${NEOPM_SOURCES}
    ${NEOPM_HEADERS}
)
target_include_directories(NeoPM PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(NeoPM PRIVATE Winux::Winux nlohmann_json::nlohmann_json)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

install(TARGETS NeoPM RUNTIME DESTINATION bin)

include(CTest)

if(BUILD_TESTING)
    add_executable(NeoPM.ProjectTemplateTests
        tests/Automated/ProjectTemplate.cpp
        src/Project/Template.cpp
    )
    target_include_directories(NeoPM.ProjectTemplateTests
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )
    target_link_libraries(NeoPM.ProjectTemplateTests
        PRIVATE nlohmann_json::nlohmann_json
    )

    add_executable(NeoPM.ProjectSdkTemplateTests
        tests/Automated/ProjectSdkTemplate.cpp
        src/Project/Template.cpp
    )
    target_include_directories(NeoPM.ProjectSdkTemplateTests
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )
    target_link_libraries(NeoPM.ProjectSdkTemplateTests
        PRIVATE nlohmann_json::nlohmann_json
    )

    add_test(
        NAME NeoPM.Cli.Help
        COMMAND "${CMAKE_COMMAND}"
            "-DNEOPM_EXECUTABLE=$<TARGET_FILE:NeoPM>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/Automated/Help.cmake"
    )
    add_test(
        NAME NeoPM.Project.Template
        COMMAND NeoPM.ProjectTemplateTests
    )
    add_test(
        NAME NeoPM.Project.SdkTemplate
        COMMAND NeoPM.ProjectSdkTemplateTests
    )
    add_test(
        NAME NeoPM.Resources.Templates
        COMMAND "${CMAKE_COMMAND}"
            "-DNEOPM_RESOURCE_DIRECTORY=${NEOPM_RESOURCE_DIRECTORY}"
            "-DNEOPM_TEMPLATE_HEADER=${NEOPM_TEMPLATE_HEADER}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/Automated/Templates.cmake"
    )
    add_test(
        NAME NeoPM.Resources.PortablePresets
        COMMAND "${CMAKE_COMMAND}"
            "-DNEOPM_RESOURCE_DIRECTORY=${NEOPM_RESOURCE_DIRECTORY}"
            "-DNEOPM_TEST_DIRECTORY=${CMAKE_CURRENT_BINARY_DIR}/tests/PortablePresets"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/Automated/PortablePresets.cmake"
    )
endif()
