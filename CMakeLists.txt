cmake_minimum_required(VERSION 3.20)
project(NovaEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(SDL_SHARED OFF)
set(SDL_STATIC ON)
set(SDL_TEST_LIBRARY OFF)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.22
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3)

add_executable(calentamiento src/main.cpp src/renderizador.cpp src/ventana.cpp)
target_link_libraries(calentamiento PRIVATE SDL3::SDL3)

option(NOVA_ASAN "Activar AddressSanitizer" OFF)

if(NOVA_ASAN)
    target_compile_options(calentamiento PRIVATE /fsanitize=address)
    target_link_options(calentamiento PRIVATE /fsanitize=address)
endif()