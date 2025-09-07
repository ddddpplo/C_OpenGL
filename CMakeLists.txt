cmake_minimum_required(VERSION 4.0)
project(C_OpenGL C)

find_package(OpenGL REQUIRED)

set(CMAKE_C_STANDARD 11)

# Including GLFW
add_subdirectory(glfw)
include_directories(glfw/include)

# Including GLAD
include_directories(glad/include)

set(SOURCE_FILES
        glad/src/glad.c
        main.c
        shader.c
        shader.h
        file_io.c
        file_io.h
)

configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/default.vert";
        "${CMAKE_CURRENT_BINARY_DIR}/default.vert";
        COPYONLY
)
configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/default.frag";
        "${CMAKE_CURRENT_BINARY_DIR}/default.frag";
        COPYONLY
)

add_executable(C_OpenGL ${SOURCE_FILES})

# Linking GLFW and OGL
target_link_libraries(C_OpenGL glfw ${GLFW_LIBRARIES} ${OPENGL_LIBRARY})
