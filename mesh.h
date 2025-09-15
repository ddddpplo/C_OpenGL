#ifndef C_OPENGL_MESH_H
#define C_OPENGL_MESH_H
#include <glad/glad.h>
#include <cglm/cglm.h>

typedef struct {
    vec3 xyz;
    vec2 uv;
} Vertex;

typedef struct {
    unsigned int VAO, VBO, EBO;
    Vertex* vertices; // secretly an array
    int* indices; // also secretly an array
    int verticesSize;
    int indicesSize;
    unsigned int texture;
    unsigned int shader;
    mat4 transform;
} Mesh;

void Mesh_create(Mesh* this, Vertex vertices[], int indices[], int verticesSize, int indicesSize, unsigned int texture, unsigned int shader);

void Mesh_generateBuffers(Mesh* this);
void Mesh_delete(const Mesh* this);

void Mesh_bindVAO(const Mesh* this);
void Mesh_draw(const Mesh* this);

#endif