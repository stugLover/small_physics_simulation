#include "gui.h"

Button startEmpSim = {
    Texture(),
    Texture(),
    glm::vec2(580.0f, 20.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    START_EMPTY_SIMULATION
};

Button startSim1 = {
    Texture(),
    Texture(),
    glm::vec2(580.0f, 80.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    START_SIMULATION_1
};

void GUI::loadMenuButtons() {
    startEmpSim.normalTexture.loadTexture("../assets/buton_n.png");
    startEmpSim.hoverTexture.loadTexture("../assets/buton_h.png");
    menuButtons.push_back(startEmpSim);
    startSim1.normalTexture.loadTexture("../assets/buton_n.png");
    startSim1.hoverTexture.loadTexture("../assets/buton_h.png");
    menuButtons.push_back(startSim1);
}