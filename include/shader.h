#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

class Shader {
public:
    Shader();
    ~Shader();

    void compileShader(const char *vertexPath, const char *fragmentPath);
    void useShader();
private:
    GLuint shaderProgram;
};

#endif // SHADER_H