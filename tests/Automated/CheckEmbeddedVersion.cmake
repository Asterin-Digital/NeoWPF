if(NOT DEFINED NEOWPF_LIBRARY_FILE OR NOT EXISTS "${NEOWPF_LIBRARY_FILE}")
    message(FATAL_ERROR "NeoWPF library not found: ${NEOWPF_LIBRARY_FILE}")
endif()

if(NOT DEFINED NEOWPF_EXPECTED_VERSION)
    message(FATAL_ERROR "Expected NeoWPF version was not provided.")
endif()

file(STRINGS "${NEOWPF_LIBRARY_FILE}" _neowpf_embedded_version
    REGEX "^NEOWPF_VERSION=" LIMIT_COUNT 1)
if(NOT "${_neowpf_embedded_version}" STREQUAL "${NEOWPF_EXPECTED_VERSION}")
    message(FATAL_ERROR
        "NeoWPF library is missing its embedded version marker "
        "${NEOWPF_EXPECTED_VERSION}: ${NEOWPF_LIBRARY_FILE}")
endif()
