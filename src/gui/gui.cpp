#include "gui.h"

GUI::GUI() {
    
}

GUI::~GUI() {

}

void GUI::loadGlyphs() {
    std::unordered_map<char, Glyph> tempGlyphs;
}

void GUI::loadFont() {
    font.loadTexture("../font.txt");
}