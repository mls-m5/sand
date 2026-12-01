
cmake_minimum_required(VERSION 3.23)
project(mjm-gamejam-2024)

# The sand simulation is several times slower without optimization
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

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



target_include_directories(
    mjm-gamejam-2024
    PUBLIC
    ${glm_SOURCE_DIR}
)


# Configure for Emscripten
if(EMSCRIPTEN)
    message(STATUS "Emscripten detected: Configuring for WebAssembly HTML output")

    set(CMAKE_EXECUTABLE_SUFFIX ".html")

    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -s USE_SDL=2")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --shell-file ${CMAKE_SOURCE_DIR}/shell.html")

    # Ensure the output file is `index.html`
    set_target_properties(mjm-gamejam-2024 PROPERTIES OUTPUT_NAME "index")
endif()
