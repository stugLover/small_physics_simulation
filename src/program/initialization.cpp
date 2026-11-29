#include "program.h"

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void mouseCallback(GLFWwindow* window, double xpos, double ypos);

bool Program::initialize() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    if (!window.initialize()) {
        std::cerr << "Failed to create window" << std::endl;
        return false;
    }

    glfwMakeContextCurrent(window.getHandle());

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    glfwSetKeyCallback(window.getHandle(), keyboardCallback);
    glfwSetCursorPosCallback(window.getHandle(), mouseCallback);
    glfwSetWindowUserPointer(window.getHandle(), this);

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

    guiShader.compileShader("../shaders/gui.vert", "../shaders/gui.frag");
    guiRenderer.initialize();

    guiShader.useShader();
    projection = glm::ortho(0.0f, 800.0f, 600.0f, 0.0f);
    projectionLoc = glGetUniformLocation(guiShader.getShaderProgram(), "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    gui.loadMenuButtons();
    gui.loadSimulationButtons();

    return true;
}

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Program* program = static_cast<Program*>(glfwGetWindowUserPointer(window));
    if (program && key >= 0 && key < 1024) {
         if (action == GLFW_PRESS) {
            program->keys[key] = true;
        } else if (action == GLFW_RELEASE) {
            program->keys[key] = false;
        }
    }
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    Program* program = static_cast<Program*>(glfwGetWindowUserPointer(window));
    if (program) {
        program->mousePosition = glm::vec2(xpos, ypos);
    }
}