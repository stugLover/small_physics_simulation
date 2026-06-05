cmake_minimum_required(VERSION 3.10)

project(MyProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(openglcalisma src/main.cpp src/glad.c
    src/window.cpp src/shader.cpp src/object.cpp src/renderer/renderer.cpp
    src/renderer/gui_renderer.cpp src/physics/physics.cpp 
    src/physics/forces_and_movement.cpp src/physics/collision_check.cpp 
    src/physics/collision_handling.cpp src/collider.cpp src/lodepng.cpp 
    src/texture.cpp 
    src/program/program.cpp src/program/initialization.cpp src/program/input.cpp
    src/program/gui_requests.cpp
    src/gui/gui.cpp src/gui/menu_buttons.cpp src/gui/simulation_buttons.cpp)

target_include_directories(openglcalisma PRIVATE include)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

target_link_libraries(openglcalisma PRIVATE OpenGL::GL glfw)