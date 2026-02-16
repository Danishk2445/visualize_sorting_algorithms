cmake_minimum_required(VERSION 3.16)
project(sorting_visualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)

add_executable(sorting_visualizer
    src/main.cpp
    src/App.cpp
    src/Menu.cpp
    src/Visualizer.cpp
    src/Sorts.cpp
)

target_include_directories(sorting_visualizer PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_TTF_INCLUDE_DIRS}
    src
)

target_link_libraries(sorting_visualizer PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
)

target_compile_options(sorting_visualizer PRIVATE
    ${SDL2_CFLAGS_OTHER}
    ${SDL2_TTF_CFLAGS_OTHER}
)
