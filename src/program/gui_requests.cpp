#include "program.h"

bool isMouseButtonPressedOnce(int button);

void Program::readAndExecuteGUIInput() {
    if (state == MENU) {
        for (size_t i = 0; i < gui.menuButtons.size(); ++i) {
            if (gui.menuButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                if (gui.menuButtons[i].type == START_SIMULATION) {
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
                } else if (gui.menuButtons[i].type == EXIT) {
                    glfwSetWindowShouldClose(window.getHandle(), true);
                }
            }
        }
    }
}

bool isMouseButtonPressedOnce(int button) {
    static std::vector<bool> previousButtons(8, false);
    bool isPressed = glfwGetMouseButton(glfwGetCurrentContext(), button) == GLFW_PRESS;
    bool wasPressed = previousButtons[button];
    previousButtons[button] = isPressed;
    return isPressed && !wasPressed;
}