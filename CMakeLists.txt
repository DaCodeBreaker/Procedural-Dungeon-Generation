cmake_minimum_required(VERSION 3.16)
project(dungeon)

find_package(SDL3 REQUIRED)
find_package(assimp REQUIRED)

add_executable(dungeon2d
    src/dungeon_rend_2d_direct.cpp
    src/dungeon_generator_2d.cpp
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp

    external/imgui/backends/imgui_impl_sdl3.cpp
    external/imgui/backends/imgui_impl_sdlrenderer3.cpp
)

add_executable(dungeon3d
    src/opengl_rend.cpp
    src/shader.cpp
    src/camera.cpp
    src/mesh.cpp
    src/model.cpp
    external/glad/src/glad.c
    src/dungeon_generator_2d.cpp
)

target_include_directories(dungeon2d PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/imgui
    ${CMAKE_SOURCE_DIR}/external/imgui/backends
)

target_include_directories(dungeon3d PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/glad/include
)

target_link_libraries(dungeon2d PRIVATE SDL3::SDL3)
target_link_libraries(dungeon3d PRIVATE SDL3::SDL3 GL)
target_link_libraries(dungeon3d PRIVATE assimp::assimp)