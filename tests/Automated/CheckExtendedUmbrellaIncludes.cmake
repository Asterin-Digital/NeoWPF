if(NOT DEFINED NEOWPF_PUBLIC_INCLUDE_DIRECTORY OR
   NOT IS_DIRECTORY "${NEOWPF_PUBLIC_INCLUDE_DIRECTORY}")
    message(FATAL_ERROR "NeoWPF public include directory was not provided")
endif()

file(GLOB_RECURSE public_headers
    "${NEOWPF_PUBLIC_INCLUDE_DIRECTORY}/*.h"
    "${NEOWPF_PUBLIC_INCLUDE_DIRECTORY}/*.hpp")

foreach(header IN LISTS public_headers)
    file(STRINGS "${header}" umbrella_includes
        REGEX [=[^[ \t]*#[ \t]*include[ \t]*[<"]NeoWPF/NeoWPFx[.]h[>"]]=])
    if(umbrella_includes)
        message(FATAL_ERROR
            "Public header ${header} includes application-only NeoWPFx.h")
    endif()
endforeach()
