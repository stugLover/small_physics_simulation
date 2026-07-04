#ifndef GUI_H
#define GUI_H

#include "texture.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <unordered_map>

enum ButtonType {
    START_EMPTY_SIMULATION,
    START_SIMULATION_1,
    RETURN_TO_MENU,
    CREATE_SQUARE,
    CREATE_CIRCLE,
    EXIT
};

struct Button {
    Texture normalTexture;
    Texture hoverTexture;

    glm::vec2 position;
    glm::vec2 size;

    bool isHovered = false;

    ButtonType type;

    bool checkHover(const glm::vec2 &point) {
        bool hovered = point.x >= position.x && point.x <= position.x + size.x &&
                       point.y >= position.y && point.y <= position.y + size.y;
        isHovered = hovered;
        return hovered;
    }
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
    void loadSimulationButtons();
    void loadFont();

    std::vector<Button> menuButtons;
    std::vector<Button> simulationButtons;
    std::vector<std::string> texts;
private:
    Texture font;
    std::unordered_map<char, Glyph> glyphs;

    void loadGlyphs();
};

#endif // GUI_H