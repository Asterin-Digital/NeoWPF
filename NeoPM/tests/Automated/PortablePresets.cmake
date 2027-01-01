set(NEOPM_TEMPLATE_DIRECTORY "${NEOPM_RESOURCE_DIRECTORY}/Templates")
set(NEOPM_SHARED_PRESETS
    "${NEOPM_TEMPLATE_DIRECTORY}/CMakePresets.json")
set(NEOPM_USER_PRESETS
    "${NEOPM_TEMPLATE_DIRECTORY}/CMakeUserPresets.json")
set(NEOPM_PROJECT_IGNORE
    "${NEOPM_TEMPLATE_DIRECTORY}/ProjectIgnore")

foreach(NEOPM_JSON_FILE IN ITEMS
        "${NEOPM_SHARED_PRESETS}"
        "${NEOPM_USER_PRESETS}")
    file(READ "${NEOPM_JSON_FILE}" NEOPM_JSON_CONTENT)
    string(JSON NEOPM_JSON_TYPE ERROR_VARIABLE NEOPM_JSON_ERROR
        TYPE "${NEOPM_JSON_CONTENT}")
    if(NEOPM_JSON_ERROR)
        message(FATAL_ERROR
            "Invalid JSON in ${NEOPM_JSON_FILE}: ${NEOPM_JSON_ERROR}")
    endif()
endforeach()

file(READ "${NEOPM_SHARED_PRESETS}" NEOPM_SHARED_PRESETS_CONTENT)
if(NEOPM_SHARED_PRESETS_CONTENT MATCHES "CMAKE_PREFIX_PATH|SDK_ROOT")
    message(FATAL_ERROR
        "Committed CMake presets must not contain a machine-local SDK path")
endif()

file(READ "${NEOPM_USER_PRESETS}" NEOPM_USER_PRESETS_CONTENT)
if(NOT NEOPM_USER_PRESETS_CONTENT MATCHES "%SDK_ROOT%")
    message(FATAL_ERROR
        "The user-preset template must contain the SDK-root field")
endif()

file(READ "${NEOPM_PROJECT_IGNORE}" NEOPM_PROJECT_IGNORE_CONTENT)
if(NOT NEOPM_PROJECT_IGNORE_CONTENT MATCHES "CMakeUserPresets\\.json")
    message(FATAL_ERROR
        "Generated projects must ignore CMakeUserPresets.json")
endif()

string(REPLACE "%PROJECT_NAME%" "PresetCheck"
    NEOPM_SHARED_PRESETS_CONTENT "${NEOPM_SHARED_PRESETS_CONTENT}")
string(REPLACE "%PROJECT_NAME%" "PresetCheck"
    NEOPM_USER_PRESETS_CONTENT "${NEOPM_USER_PRESETS_CONTENT}")
string(REPLACE "%SDK_ROOT%" "/tmp/neopm-sdk"
    NEOPM_USER_PRESETS_CONTENT "${NEOPM_USER_PRESETS_CONTENT}")
file(MAKE_DIRECTORY "${NEOPM_TEST_DIRECTORY}")
file(WRITE "${NEOPM_TEST_DIRECTORY}/CMakePresets.json"
    "${NEOPM_SHARED_PRESETS_CONTENT}")
file(WRITE "${NEOPM_TEST_DIRECTORY}/CMakeUserPresets.json"
    "${NEOPM_USER_PRESETS_CONTENT}")

execute_process(
    COMMAND "${CMAKE_COMMAND}" --list-presets
    WORKING_DIRECTORY "${NEOPM_TEST_DIRECTORY}"
    RESULT_VARIABLE NEOPM_PRESET_RESULT
    OUTPUT_VARIABLE NEOPM_PRESET_OUTPUT
    ERROR_VARIABLE NEOPM_PRESET_ERROR
)
if(NOT NEOPM_PRESET_RESULT EQUAL 0)
    message(FATAL_ERROR
        "CMake rejected the generated preset pair: ${NEOPM_PRESET_ERROR}")
endif()
if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    if(NOT NEOPM_PRESET_OUTPUT MATCHES "linux-debug" OR
       NEOPM_PRESET_OUTPUT MATCHES "windows-debug")
        message(FATAL_ERROR
            "CMake did not select the Linux presets for this host: ${NEOPM_PRESET_OUTPUT}")
    endif()
elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
    if(NOT NEOPM_PRESET_OUTPUT MATCHES "windows-debug" OR
       NEOPM_PRESET_OUTPUT MATCHES "linux-debug")
        message(FATAL_ERROR
            "CMake did not select the Windows presets for this host: ${NEOPM_PRESET_OUTPUT}")
    endif()
endif()
