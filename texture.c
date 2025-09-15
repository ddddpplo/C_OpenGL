#include "texture.h"
#include "stb/stb_image.h"
#include <stdbool.h>
#include <glad/glad.h>

unsigned int loadTexture(const char* filename) {
    int width, height, channelCount;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* bytes = stbi_load(filename, &width, &height, &channelCount, 0);
    int colorType;
    if (channelCount == 1) {
        colorType = GL_RED;
    } else if (channelCount == 3) {
        colorType = GL_RGB;
    } else {
        colorType = GL_RGBA;
    }
    unsigned int texture;
    glGenTextures(1, &texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexImage2D(GL_TEXTURE_2D, 0, colorType, width, height, 0, colorType, GL_UNSIGNED_BYTE, bytes);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(bytes);
    glBindTexture(GL_TEXTURE_2D, 0);
    return texture;
}
