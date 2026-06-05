#include "program.h"

bool isKeyPressedOnce(int key);

void Program::processInput(GLfloat deltaTime) {
    if (keys[GLFW_KEY_ESCAPE]) {
        glfwSetWindowShouldClose(window.getHandle(), true);
    }
    if (state == MENU) {

    }
    else if (state == RUNNING) {
        if (isKeyPressedOnce(GLFW_KEY_1)) {
            tempFunction();
            objects.back()->setVelocity(0.0f, -0.5f);
        }
        if (isKeyPressedOnce(GLFW_KEY_BACKSPACE)) {
            if (objects.size() > 1) {
                objects.pop_back();
            }
        }
    }
}

bool isKeyPressedOnce(int key) {
    static std::vector<bool> previousKeys(1024, false);
    bool isPressed = glfwGetKey(glfwGetCurrentContext(), key) == GLFW_PRESS;
    bool wasPressed = previousKeys[key];
    previousKeys[key] = isPressed;
    return isPressed && !wasPressed;
}