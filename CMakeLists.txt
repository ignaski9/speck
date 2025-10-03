cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(speck src/main.cpp
        src/head/particle.h
        src/head/engine/engine.h
        src/head/particle_system.h
        src/head/constants.h
)
target_compile_features(speck PRIVATE cxx_std_17)
target_link_libraries(speck PRIVATE SFML::Graphics SFML::System)
