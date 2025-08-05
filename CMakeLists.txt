cmake_minimum_required(VERSION 3.20)

project(VirtualMuseum)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall -Wextra")
endif()

include_directories(include)
include_directories(include/Model/Data)
include_directories(include/Model/Services)
include_directories(include/Model/Managers)
include_directories(include/View/UI)
include_directories(include/View/Rendering)
include_directories(include/ViewModel)
include_directories(external)
include_directories(external/imgui)
include_directories(external/glfw)
include_directories(external/glm)
include_directories(external/stb)
include_directories(external/glad)
include_directories(external/tinygltf)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

set(SOURCES
    src/main.cpp
    src/ViewModel/MuseumSimulation.cpp
    src/Model/Data/Camera.cpp
    src/Model/Data/MuseumObject.cpp
    src/Model/Data/Robot.cpp
    src/Model/Data/RobotArm.cpp
    src/Model/Services/TextureManager.cpp
    src/Model/Services/ResourceManager.cpp
    src/Model/Services/GLTFLoader.cpp
    src/Model/Managers/SceneManager.cpp
    src/Model/Managers/Light.cpp
    src/View/UI/UIController.cpp
    src/View/Rendering/Renderer.cpp
    src/View/Rendering/GeometryRenderer.cpp
    src/View/Rendering/shader.cpp
    external/glad/glad.c
    external/tinygltf/tinygltf_impl.cpp
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_impl_glfw.cpp
    external/imgui/imgui_impl_opengl3.cpp
)

add_executable(VirtualMuseum ${SOURCES})

target_link_libraries(VirtualMuseum 
    OpenGL::GL 
    glfw 
    ${CMAKE_DL_LIBS}
)

if(UNIX AND NOT APPLE)
    target_link_libraries(VirtualMuseum pthread)
endif()
