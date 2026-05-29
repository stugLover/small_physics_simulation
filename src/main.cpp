#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <program.h>

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    Program program;
    if (!program.initialize()) {
        std::cerr << "Failed to initialize program" << std::endl;
        return -1;
    }

    program.run();
    
    glfwTerminate();
    return 0;
}