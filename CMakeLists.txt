cmake_minimum_required(VERSION 4.0)
project(C_OpenGL C)

find_package(OpenGL REQUIRED)

set(CMAKE_C_STANDARD 11)

add_subdirectory(glfw)
add_subdirectory(cglm)
include_directories(glfw/include)
include_directories(glad/include)
include_directories(stb/include)
include_directories(cglm/include)

set(SOURCE_FILES
        glad/src/glad.c
        main.c
        shader.c
        shader.h
        file_io.c
        file_io.h
        mesh.c
        mesh.h
        stb.c
        texture.c
        texture.h
)

configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/default.vert"
        "${CMAKE_CURRENT_BINARY_DIR}/default.vert"
        COPYONLY
)
configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/default.frag"
        "${CMAKE_CURRENT_BINARY_DIR}/default.frag"
        COPYONLY
)

add_executable(C_OpenGL ${SOURCE_FILES})

# Linking GLFW and OGL
target_link_libraries(C_OpenGL glfw ${GLFW_LIBRARIES} ${OPENGL_LIBRARY})
target_link_libraries(C_OpenGL cglm)
