cmake_minimum_required(VERSION 3.16)
project(dungeon)

find_package(SDL3 REQUIRED)

add_executable(${PROJECT_NAME} src/main.cpp)

include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)