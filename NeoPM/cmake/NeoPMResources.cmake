set(NEOPM_RESOURCE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/resources")
file(GLOB_RECURSE NEOPM_RESOURCE_FILES CONFIGURE_DEPENDS
    "${NEOPM_RESOURCE_DIRECTORY}/*"
)
list(SORT NEOPM_RESOURCE_FILES)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${NEOPM_RESOURCE_FILES}
)

set(NEOPM_TEMPLATE_HEADER
    "${CMAKE_CURRENT_SOURCE_DIR}/include/NeoPM/Resources/CMakeTemplate.h")
set(NEOPM_TEMPLATE_HEADER_CONTENT [=[
/*
Copyright (c) 2027 Asterin Digital

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

/*
Generated from resources. Do not edit directly.
*/

#pragma once

#include <string_view>

namespace NeoPM::Resources {

]=])

set(NEOPM_TEMPLATE_SYMBOLS)
foreach(NEOPM_RESOURCE_FILE IN LISTS NEOPM_RESOURCE_FILES)
    if(IS_DIRECTORY "${NEOPM_RESOURCE_FILE}")
        continue()
    endif()

    get_filename_component(NEOPM_TEMPLATE_NAME "${NEOPM_RESOURCE_FILE}" NAME_WE)
    string(MAKE_C_IDENTIFIER "${NEOPM_TEMPLATE_NAME}" NEOPM_TEMPLATE_SYMBOL)
    if(NEOPM_TEMPLATE_SYMBOL IN_LIST NEOPM_TEMPLATE_SYMBOLS)
        message(FATAL_ERROR
            "Duplicate NeoPM resource name: ${NEOPM_TEMPLATE_SYMBOL}")
    endif()
    list(APPEND NEOPM_TEMPLATE_SYMBOLS "${NEOPM_TEMPLATE_SYMBOL}")

    file(READ "${NEOPM_RESOURCE_FILE}" NEOPM_TEMPLATE_CONTENT)
    string(SHA256 NEOPM_TEMPLATE_HASH "${NEOPM_TEMPLATE_SYMBOL}")
    string(SUBSTRING "${NEOPM_TEMPLATE_HASH}" 0 8 NEOPM_TEMPLATE_HASH)
    set(NEOPM_TEMPLATE_DELIMITER "N${NEOPM_TEMPLATE_HASH}")
    string(FIND "${NEOPM_TEMPLATE_CONTENT}"
        ")${NEOPM_TEMPLATE_DELIMITER}\""
        NEOPM_TEMPLATE_DELIMITER_POSITION
    )
    if(NOT NEOPM_TEMPLATE_DELIMITER_POSITION EQUAL -1)
        message(FATAL_ERROR
            "NeoPM resource contains its generated raw-string delimiter: ${NEOPM_RESOURCE_FILE}")
    endif()

    string(APPEND NEOPM_TEMPLATE_HEADER_CONTENT
        "inline constexpr std::string_view ${NEOPM_TEMPLATE_SYMBOL}Template = "
        "R\"${NEOPM_TEMPLATE_DELIMITER}(${NEOPM_TEMPLATE_CONTENT})${NEOPM_TEMPLATE_DELIMITER}\";\n\n"
    )
endforeach()
string(APPEND NEOPM_TEMPLATE_HEADER_CONTENT "}\n")

file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/NeoPM/Resources")
if(EXISTS "${NEOPM_TEMPLATE_HEADER}")
    file(READ "${NEOPM_TEMPLATE_HEADER}" NEOPM_EXISTING_TEMPLATE_HEADER)
endif()
if(NOT "${NEOPM_EXISTING_TEMPLATE_HEADER}" STREQUAL
   "${NEOPM_TEMPLATE_HEADER_CONTENT}")
    file(WRITE "${NEOPM_TEMPLATE_HEADER}" "${NEOPM_TEMPLATE_HEADER_CONTENT}")
endif()
