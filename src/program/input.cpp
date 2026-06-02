#include "program.h"

bool isKeyPressedOnce(int key);

void Program::processInput(GLfloat deltaTime) {
    if (keys[GLFW_KEY_ESCAPE]) {
        glfwSetWindowShouldClose(window.getHandle(), true);
    }
    if (state == MENU) {
        if (isKeyPressedOnce(GLFW_KEY_ENTER)) {
            state = RUNNING;
            std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(0.0f));
            obj->setMomentOfInertia(0.0f);
            std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new PolygonCollider());
            std::vector<glm::vec2> vertices = {
                glm::vec2(-5.0f, 0.1f),
                glm::vec2(5.0f, 0.1f),
                glm::vec2(5.0f, -0.1f),
                glm::vec2(-5.0f, -0.1f)
            };
            collider->setVertices(vertices);
            obj->setSize(10.0f, 0.2f);
            obj->setCollider(std::move(collider));
            obj->texture.loadTexture("../crate_0.png");
            objects.push_back(std::move(obj));
            objects.back()->setPosition(0.0f, -1.5f);
        }
    } else if (state == RUNNING) {
        if (isKeyPressedOnce(GLFW_KEY_ENTER)) {
            state = MENU;
            objects.clear();
        }
        if (isKeyPressedOnce(GLFW_KEY_SPACE)) {
            tempFunction();
            objects.back()->setVelocity(0.0f, -0.5f);
        }
        if (isKeyPressedOnce(GLFW_KEY_BACKSPACE)) {
            if (!objects.empty()) {
                objects.pop_back();
            }
        }
        if (isKeyPressedOnce(GLFW_KEY_R)) {
            objects.clear();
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