cmake_minimum_required(VERSION 3.20)

project(%PROJECT_NAME% LANGUAGES CXX)

find_package(NeoWPF %SDK_VERSION% CONFIG REQUIRED)

add_executable(%PROJECT_NAME%
    src/main.cpp
)

target_compile_features(%PROJECT_NAME% PRIVATE cxx_std_20)
target_link_libraries(%PROJECT_NAME% PRIVATE NeoWPF::NeoWPF)
