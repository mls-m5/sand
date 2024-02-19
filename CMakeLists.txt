
cmake_minimum_required(VERSION 3.23)
project(mjm-gamejam-2024)

add_subdirectory(lib)

add_executable(
    mjm-gamejam-2024
    src/main.cpp
    src/game.cpp
    src/tank.cpp
    src/projectile.cpp
    src/particle.cpp
    src/star.cpp
    src/smoke.cpp
    )

target_compile_features(
    mjm-gamejam-2024
    PRIVATE
    cxx_std_17
    )

find_package(Threads)
target_link_libraries(
    mjm-gamejam-2024
    PRIVATE
    ${CMAKE_THREAD_LIBS_INIT}
    sdlpp

    )
