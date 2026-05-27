#include "program.h"

Program::Program() : window(800, 600, "OpenGL Window") {

}

Program::~Program() {

}

bool Program::initialize() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }

    if (!window.initialize()) {
        std::cerr << "Failed to create window" << std::endl;
        return false;
    }

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    simShader.compileShader("../shaders/shader.vert", "../shaders/shader.frag");
    renderer.initialize();

    simShader.useShader();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    int projectionLoc = glGetUniformLocation(simShader.getShaderProgram(), "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -5.0f));
    int viewLoc = glGetUniformLocation(simShader.getShaderProgram(), "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    return true;
}

void Program::run() {
    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = glfwGetTime();
    while (!window.shouldClose()) {
        window.pollEvents();
        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(deltaTime);
        update(deltaTime);
        render();
        window.swapBuffers();
    }
}

void Program::processInput(GLfloat deltaTime) {
    if (glfwGetKey(window.getHandle(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window.getHandle(), true);
    }
    if (state == MENU) {
        if (glfwGetKey(window.getHandle(), GLFW_KEY_ENTER) == GLFW_PRESS) {
            state = RUNNING;
        }
    } else if (state == RUNNING) {
        // Handle game input here
    }
}

void Program::update(GLfloat deltaTime) {
    if (state == RUNNING) {
        physics.update(objects, deltaTime);
    }
}

void Program::render() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
    if (state == RUNNING) {
        renderer.render(&simShader, objects);
    } else if (state == MENU) {
        // Render menu here
    }
}