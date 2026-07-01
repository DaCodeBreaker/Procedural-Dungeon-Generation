cmake_minimum_required(VERSION 3.16)
project(dungeon)

find_package(SDL3 REQUIRED)

add_executable(${PROJECT_NAME} src/dungeon_rend_gen_2d.cpp external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp

    external/imgui/backends/imgui_impl_sdl3.cpp
    external/imgui/backends/imgui_impl_sdlrenderer3.cpp)

include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/external/imgui
    external/imgui/backends)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)