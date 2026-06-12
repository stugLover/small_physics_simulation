#include "gui.h"

Button returnMenu {
    Texture(),
    Texture(),
    glm::vec2(580.0f, 20.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    RETURN_TO_MENU
};

Button createSquare {
    Texture(),
    Texture(),
    glm::vec2(580.0f, 80.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    CREATE_SQUARE
};

Button createCircle {
    Texture(),
    Texture(),
    glm::vec2(580.0f, 140.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    CREATE_CIRCLE
};

void GUI::loadSimulationButtons() {
    returnMenu.normalTexture.loadTexture("../assets/buton_n.png");
    returnMenu.hoverTexture.loadTexture("../assets/buton_h.png");
    simulationButtons.push_back(returnMenu);
    createSquare.normalTexture.loadTexture("../assets/buton_n.png");
    createSquare.hoverTexture.loadTexture("../assets/buton_h.png");
    simulationButtons.push_back(createSquare);
    createCircle.normalTexture.loadTexture("../assets/buton_n.png");
    createCircle.hoverTexture.loadTexture("../assets/buton_h.png");
    simulationButtons.push_back(createCircle);
}