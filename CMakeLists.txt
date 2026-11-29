cmake_minimum_required(VERSION 3.16)

project(lastro_engine
    VERSION 1.0.0
    DESCRIPTION "Simulador acadêmico de validação de lastros e garantias interbancárias"
    LANGUAGES CXX
)

add_executable(lastro_engine
    src/main.cpp
)

target_include_directories(lastro_engine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(lastro_engine PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(lastro_engine PRIVATE /W4)
else()
    target_compile_options(lastro_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()
