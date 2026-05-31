#include "gui.h"

GUI::GUI() {

}

GUI::~GUI() {

}

void GUI::useMenuButtons() {
    for (size_t i = 0; i < menuButtonFunctions.size(); ++i) {
        if (menuButtons[i].isPressed) {
            menuButtonFunctions[i]();
            menuButtons[i].isPressed = false;
        }
    }
}