#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <window.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <renderer.h>
#include <physics.h>

Shader shader;
Renderer renderer;
Object object1;
Physics physics;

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

    glEnable(GL_DEPTH_TEST);

    shader.compileShader("../shaders/shader.vert", "../shaders/shader.frag");
    renderer.initialize();

    shader.useShader();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    int projectionLoc = glGetUniformLocation(shader.getShaderProgram(), "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
    int viewLoc = glGetUniformLocation(shader.getShaderProgram(), "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = glfwGetTime();

    object1.setPosition(1.0f, 0.0f);
    physics.setGravity(-2.0f);
    
    while (!window.shouldClose())
    {
        window.pollEvents();

        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        physics.handleMovement(&object1, deltaTime);
        physics.applyGravity(&object1, deltaTime);
        if (object1.getPosition().y < -1.0f) {
            object1.setPosition(object1.getPosition().x, 7.0f);
            object1.setVelocity(0.0f, 0.0f);
        }
        renderer.render(&shader, &object1);

        window.swapBuffers();
    }
    

    object1.~Object();
    renderer.~Renderer();
    shader.~Shader();
    window.~Window();
    glfwTerminate();
    return 0;
}