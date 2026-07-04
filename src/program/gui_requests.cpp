#include "program.h"

bool isMouseButtonPressedOnce(int button);

void Program::readAndExecuteGUIInput() {
    if (state == MENU) {
        for (size_t i = 0; i < gui.menuButtons.size(); ++i) {
            switch (gui.menuButtons[i].type) {
                case START_EMPTY_SIMULATION:
                    if (gui.menuButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                        state = RUNNING;
                        std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(0.0f, 0.0f));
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
                    break;
                case START_SIMULATION_1:
                    if (gui.menuButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                        state = RUNNING;
                        std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(0.0f, 0.0f));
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

                        std::unique_ptr<Object> ball = std::unique_ptr<Object>(new Object(1.0f, 1.0f));
                        std::unique_ptr<Collider> ballCollider = std::unique_ptr<Collider>(new CircleCollider());
                        ballCollider->setRadius(0.25f);
                        ball->setShape(CIRCLE);
                        ball->setSize(0.5f, 0.5f);
                        ball->setCollider(std::move(ballCollider));
                        ball->texture.loadTexture("../assets/circle.png");
                        objects.push_back(std::move(ball));
                        objects.back()->setPosition(0.0f, 2.0f);
                    }
                case EXIT:
                    if (gui.menuButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                        glfwSetWindowShouldClose(window.getHandle(), true);
                    }
                    break;
                default:
                    break;
            }
        }
    }
    else {
        for (size_t i = 0; i < gui.simulationButtons.size(); ++i) {
            switch (gui.simulationButtons[i].type) {
                case RETURN_TO_MENU:
                    if (gui.simulationButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                        objects.clear();
                        state = MENU;
                    }
                    break;
                case CREATE_SQUARE:
                    if (gui.simulationButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                        std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(1.0f, 1.0f));
                        std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new PolygonCollider());
                        std::vector<glm::vec2> vertices = {
                            glm::vec2(-0.25f, 0.25f),
                            glm::vec2(0.25f, 0.25f),
                            glm::vec2(0.25f, -0.25f),
                            glm::vec2(-0.25f, -0.25f)
                        };
                        collider->setVertices(vertices);
                        obj->setSize(0.5f, 0.5f);
                        obj->setCollider(std::move(collider));
                        obj->texture.loadTexture("../assets/square.png");
                        objects.push_back(std::move(obj));
                        objects.back()->setPosition(0.0f, 0.0f);
                    }
                    break;
                case CREATE_CIRCLE:
                    if (gui.simulationButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                        std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(1.0f, 1.0f));
                        std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new CircleCollider());
                        collider->setRadius(0.25f);
                        obj->setShape(CIRCLE);
                        obj->setSize(0.5f, 0.5f);
                        obj->setCollider(std::move(collider));
                        obj->texture.loadTexture("../assets/circle.png");
                        objects.push_back(std::move(obj));
                        objects.back()->setPosition(0.0f, 0.0f);
                    }
                    break;
                case EXIT:
                    if (gui.simulationButtons[i].checkHover(mousePosition) && isMouseButtonPressedOnce(GLFW_MOUSE_BUTTON_LEFT)) {
                        glfwSetWindowShouldClose(window.getHandle(), true);
                    }
                    break;
                default:
                    break;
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