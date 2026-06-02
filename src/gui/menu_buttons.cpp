#include "gui.h"

Button button1 = {
    Texture(),
    Texture(),
    glm::vec2(580.0f, 20.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    START_SIMULATION
};

void GUI::loadMenuButtons() {
    button1.normalTexture.loadTexture("../buton.png");
    button1.hoverTexture.loadTexture("../reisen.png");
    menuButtons.push_back(button1);
}