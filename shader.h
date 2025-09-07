#ifndef C_OPENGL_SHADER_H
#define C_OPENGL_SHADER_H

#include <glad/glad.h>
#include "file_io.h"

unsigned int createShaderProgram(const char* vertFilename, const char* fragFilename);


#endif C_OPENGL_SHADER_H