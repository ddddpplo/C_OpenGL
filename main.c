#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdbool.h>
#include "shader.h"
#include "mesh.h"
#include "texture.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
int currentScreenWidth = SCREEN_WIDTH;
int currentScreenHeight = SCREEN_HEIGHT;

float vertices[] = {
    -0.5f, -0.5f, 0.0f,
    0.5f, -0.5f, 0.0f,
    -0.5f,  0.5f, 0.0f,
    0.5f, 0.5f, 0.0f
};

Vertex vertices2[] = {
    {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f} },
    {{0.5f, -0.5f, 0.0f}, {1.0f, 0.0f} },
    {{-0.5f, 0.5f, 0.0f}, {0.0f, 1.0f} },
    {{0.5f, 0.5f, 0.0f}, {1.0f, 1.0f} },
};

int indices[] = {
    0, 1, 2,
    1, 2, 3
};

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGL", NULL, NULL);
    if (window == NULL) {
        printf("Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialize GLAD\n");
        return -1;
    }

    unsigned int shaderProgram = createShaderProgram("default.vert", "default.frag");

    Mesh rectangle;
    Mesh_create(&rectangle, vertices2, indices, sizeof(vertices2), sizeof(indices), loadTexture("michael.png"), shaderProgram);

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe mode

    //glfwSwapInterval(0);

    mat4 cameraProjection;
    glm_translate(rectangle.transform, (vec3){0.0f, 0.0f, -1.0f});

    while (!glfwWindowShouldClose(window)) {
        processInput(window);
        glClearColor(0.11f, 0.29f, 0.47f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glm_rotate(rectangle.transform, glm_rad(2.0f), GLM_YUP);
        glm_perspective(glm_rad(90.0f), (float)currentScreenWidth/(float)currentScreenHeight, 0.1f, 500.0f, cameraProjection);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "cameraProjection"), 1, GL_FALSE, (const float*)cameraProjection);
        Mesh_draw(&rectangle);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    Mesh_delete(&rectangle);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    currentScreenWidth = width;
    currentScreenHeight = height;
}