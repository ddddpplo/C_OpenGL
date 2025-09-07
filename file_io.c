#include "file_io.h"

char* read_file(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) {
        printf("File not found\n");
        return NULL;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    char* buffer = malloc(size + 1);
    if (!buffer) {
        fclose(f);
        return NULL;
    }

    size_t read_size = fread(buffer, 1, size, f);
    buffer[read_size] = '\0';

    fclose(f);
    return buffer;
}