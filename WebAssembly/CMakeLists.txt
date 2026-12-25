cmake_minimum_required(VERSION 3.14)

project(SMB1_Randomizer_WebAssembly LANGUAGES CXX)

if(NOT EMSCRIPTEN)
    message(FATAL_ERROR "Configure this project with the Emscripten CMake toolchain.")
endif()

add_executable(smb1_randomizer randomizer_stub.cpp)
set_target_properties(smb1_randomizer PROPERTIES SUFFIX ".js")

target_compile_features(smb1_randomizer PRIVATE cxx_std_17)
target_link_options(smb1_randomizer PRIVATE
    "--no-entry"
    "-sENVIRONMENT=web"
    "-sEXPORTED_FUNCTIONS=_randomize_rom"
    "-sMODULARIZE=1"
    "-sEXPORT_NAME=createSmb1Randomizer"
)
