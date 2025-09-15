#include "mesh.h"
#include "texture.h"

void Mesh_create(Mesh* this, Vertex vertices[], int indices[], int verticesSize, int indicesSize, unsigned int texture, unsigned int shader) {
    this->vertices = vertices;
    this->indices = indices;
    this->verticesSize = verticesSize;
    this->indicesSize = indicesSize;
    this->texture = texture;
    this->shader = shader;
    glm_mat4_identity(this->transform);
    Mesh_generateBuffers(this);
}

void Mesh_generateBuffers(Mesh* this) {
    // create the buffers
    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);
    glGenBuffers(1, &this->EBO);
    // bind the VAO
    glBindVertexArray(this->VAO);

    // bind the VBO to the VAO and set its data
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, this->verticesSize, this->vertices, GL_STATIC_DRAW);

    // bind the EBO to the VAO and set its data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, this->indicesSize, this->indices, GL_STATIC_DRAW);

    // tell the vertex shader the layout of the VBO
    // I feel like I should make a function for this
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)sizeof(vec3));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    // unbind the stuff from the VAO after the data is set
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // unbind the VAO, maybe not necessary
    glBindVertexArray(0);
}

void Mesh_delete(const Mesh* this) {
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
    glDeleteBuffers(1, &this->EBO);
    glDeleteTextures(1, &this->texture);
}

void Mesh_bindVAO(const Mesh* this) {
    glBindVertexArray(this->VAO);
}

void Mesh_draw(const Mesh* this) {
    Mesh_bindVAO(this);
    glUseProgram(this->shader);
    glUniformMatrix4fv(glGetUniformLocation(this->shader, "modelTransform"), 1, GL_FALSE, (const float*)this->transform);
    glBindTexture(GL_TEXTURE_2D, this->texture);
    glDrawElements(GL_TRIANGLES, this->indicesSize, GL_UNSIGNED_INT, 0);
}