cmake_minimum_required(VERSION 3.30)
project(bouncy_balls)

set(CMAKE_CXX_STANDARD 20)

set(SFML_STATIC_LIBRARIES TRUE)
set(CMAKE_EXE_LINKER_FLAGS "-static")
set(CMAKE_CXX_FLAGS "-static")

add_executable(bouncy_balls main.cpp
        core/Ball.cpp
        core/Ball.h
        core/Ring.cpp
        core/Ring.h
        core/Simulation.cpp
        core/Simulation.h)


include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
FETCHCONTENT_DECLARE(SFML GIT_REPOSITORY https://github.com/SFML/SFML.git GIT_TAG 3.0.0)
FETCHCONTENT_MAKEAVAILABLE(SFML)

target_link_libraries(bouncy_balls
        sfml-system
        sfml-window
        sfml-graphics
        sfml-audio
)

target_include_directories(bouncy_balls PRIVATE
        ${sfml_SOURCE_DIR}/include
)