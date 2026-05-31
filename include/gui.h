#ifndef GUI_H
#define GUI_H

#include "texture.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <unordered_map>
#include <functional>

struct Button {
    Texture normalTexture;
    Texture hoverTexture;
    Texture pressedTexture;

    glm::vec2 position;
    glm::vec2 size;

    bool isHovered;
    bool isPressed;

    GLuint functionID;
};

struct Glyph {
    glm::vec2 uvMin;
    glm::vec2 uvMax;
    GLfloat width;
    GLfloat height;
    GLfloat advance;
};

class GUI {
public:
    GUI();
    ~GUI();

    void loadMenuButtons();
    void useMenuButtons();

    std::vector<Button> menuButtons;
    std::vector<std::function<void()>> menuButtonFunctions;
    std::vector<Button> simulationButtons;
    std::vector<std::function<void()>> simulationButtonFunctions;
    std::vector<std::string> texts;
private:
    std::unordered_map<char, Glyph> glyphs;
};

#endif // GUI_H