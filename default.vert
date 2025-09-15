#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 texCoord;

uniform mat4 cameraProjection;
uniform mat4 modelTransform;

void main() {
    gl_Position = cameraProjection * modelTransform * vec4(aPos, 1.0);
    texCoord = aTexCoord;
}