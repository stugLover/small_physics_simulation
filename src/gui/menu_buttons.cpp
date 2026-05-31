#include "gui.h"

Button button1 = {
    Texture(),
    Texture(),
    Texture(),
    glm::vec2(580.0f, 20.0f),
    glm::vec2(200.0f, 50.0f),
    false,
    false,
    0
};

void button1Function() {
    std::cout << "Button 1 clicked!" << std::endl;
}

void GUI::loadMenuButtons() {
    button1.normalTexture.loadTexture("../buton.png");
    button1.hoverTexture.loadTexture("../buton.png");
    button1.pressedTexture.loadTexture("../buton.png");
    menuButtons.push_back(button1);
    menuButtonFunctions.push_back(button1Function);
}