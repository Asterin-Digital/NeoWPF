if(NOT DEFINED NEOWPF_BUILD_INFO_TEMPLATE OR
   NOT EXISTS "${NEOWPF_BUILD_INFO_TEMPLATE}")
    message(FATAL_ERROR "NeoWPF build info template not found.")
endif()

if(NOT DEFINED NEOWPF_BUILD_INFO_HEADER OR
   NOT DEFINED NEOWPF_VERSION_STRING)
    message(FATAL_ERROR "NeoWPF build info output and version are required.")
endif()

string(TIMESTAMP NEOWPF_BUILD_TIME "%Y-%m-%d %H:%M:%S UTC" UTC)
file(READ "${NEOWPF_BUILD_INFO_TEMPLATE}" _neowpf_build_info)
string(CONFIGURE "${_neowpf_build_info}" _neowpf_build_info @ONLY)
file(WRITE "${NEOWPF_BUILD_INFO_HEADER}" "${_neowpf_build_info}")
