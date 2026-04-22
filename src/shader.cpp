#include <shader.h>
#include <fstream>
#include <sstream>

Shader::Shader() {
    
}

Shader::~Shader() {
    glDeleteProgram(shaderProgram);
}

void Shader::compileShader(const char *vertexPath, const char *fragmentPath) {
    std::ifstream vertexShaderFile(vertexPath);
    std::stringstream vertexShaderStream;
    vertexShaderStream << vertexShaderFile.rdbuf();
    std::string vertexShaderSourceStr = vertexShaderStream.str();

    std::ifstream fragmentShaderFile(fragmentPath);
    std::stringstream fragmentShaderStream;
    fragmentShaderStream << fragmentShaderFile.rdbuf();
    std::string fragmentShaderSourceStr = fragmentShaderStream.str();

    GLuint vertexShader, fragmentShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char* vertexShaderSource = vertexShaderSourceStr.c_str();
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fragmentShaderSource = fragmentShaderSourceStr.c_str();
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::useShader() {
    glUseProgram(shaderProgram);
}

GLuint Shader::getShaderProgram() const {
    return shaderProgram;
}