#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <window.h>
#include <fstream>
#include <sstream>
#include <glm/glm.hpp>
#include <shader.h>
#include <renderer.h>

Shader shader;
Renderer renderer;

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    Window window(800, 600, "OpenGL Window");
    if (!window.initialize()) {
        std::cerr << "Failed to create window" << std::endl;
        return -1;
    }

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    shader.compileShader("../shaders/shader.vert", "../shaders/shader.frag");
    renderer.initialize();

    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = glfwGetTime();
    
    while (!window.shouldClose())
    {
        window.pollEvents();

        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        shader.useShader();
        renderer.render();

        window.swapBuffers();
    }
    

    renderer.~Renderer();
    shader.~Shader();
    window.~Window();
    glfwTerminate();
    return 0;
}