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

inline constexpr std::string_view CMakeListsTemplate = R"N504d6e6f(cmake_minimum_required(VERSION 3.20)

project(%PROJECT_NAME% LANGUAGES CXX)

find_package(NeoWPF %SDK_VERSION% CONFIG REQUIRED)

add_executable(%PROJECT_NAME%
    src/main.cpp
)

target_compile_features(%PROJECT_NAME% PRIVATE cxx_std_20)
target_link_libraries(%PROJECT_NAME% PRIVATE NeoWPF::NeoWPF)
)N504d6e6f";

inline constexpr std::string_view CMakePresetsTemplate = R"Nb4086466({
    "version": 3,
    "configurePresets": [
        {
            "name": "windows-base",
            "hidden": true,
            "generator": "Ninja Multi-Config",
            "binaryDir": "${sourceDir}/out/build/${presetName}",
            "condition": {
                "type": "equals",
                "lhs": "${hostSystemName}",
                "rhs": "Windows"
            }
        },
        {
            "name": "linux-base",
            "hidden": true,
            "generator": "Ninja Multi-Config",
            "binaryDir": "${sourceDir}/out/build/${presetName}",
            "condition": {
                "type": "equals",
                "lhs": "${hostSystemName}",
                "rhs": "Linux"
            }
        }
    ]
}
)Nb4086466";

inline constexpr std::string_view CMakeUserPresetsTemplate = R"N716c4a39({
    "version": 3,
    "configurePresets": [
        {
            "name": "windows-debug",
            "displayName": "%PROJECT_NAME% Windows Debug",
            "inherits": "windows-base",
            "cacheVariables": {
                "CMAKE_PREFIX_PATH": "%SDK_ROOT%"
            }
        },
        {
            "name": "windows-release",
            "displayName": "%PROJECT_NAME% Windows Release",
            "inherits": "windows-base",
            "cacheVariables": {
                "CMAKE_PREFIX_PATH": "%SDK_ROOT%"
            }
        },
        {
            "name": "linux-debug",
            "displayName": "%PROJECT_NAME% Linux Debug",
            "inherits": "linux-base",
            "cacheVariables": {
                "CMAKE_PREFIX_PATH": "%SDK_ROOT%"
            }
        },
        {
            "name": "linux-release",
            "displayName": "%PROJECT_NAME% Linux Release",
            "inherits": "linux-base",
            "cacheVariables": {
                "CMAKE_PREFIX_PATH": "%SDK_ROOT%"
            }
        }
    ],
    "buildPresets": [
        {
            "name": "windows-debug",
            "configurePreset": "windows-debug",
            "configuration": "Debug"
        },
        {
            "name": "windows-release",
            "configurePreset": "windows-release",
            "configuration": "Release"
        },
        {
            "name": "linux-debug",
            "configurePreset": "linux-debug",
            "configuration": "Debug"
        },
        {
            "name": "linux-release",
            "configurePreset": "linux-release",
            "configuration": "Release"
        }
    ]
}
)N716c4a39";

inline constexpr std::string_view ProjectIgnoreTemplate = R"Nb54caf83(CMakeUserPresets.json
out/
)Nb54caf83";

}
