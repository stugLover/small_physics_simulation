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
    startSim.normalTexture.loadTexture("../assets/buton_n.png");
    startSim.hoverTexture.loadTexture("../assets/buton_h.png");
    menuButtons.push_back(startSim);
}