#include "gui.h"

Button startSim = {
    Texture(),
    Texture(),
    glm::vec2(580.0f, 20.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    START_SIMULATION
};

void GUI::loadMenuButtons() {
    startSim.normalTexture.loadTexture("../buton.png");
    startSim.hoverTexture.loadTexture("../reisen.png");
    menuButtons.push_back(startSim);
}