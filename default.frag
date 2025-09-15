#version 330 core

out vec4 FragColor;
in vec2 texCoord;

uniform sampler2D tex0;

void main() {
    FragColor = vec4(texCoord, 0.0f, 1.0f);//vec4(0.21f, 0.15f, 0.42f, 1.0f);
    FragColor = texture(tex0, texCoord);
}