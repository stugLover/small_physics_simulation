#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <shader.h>
#include <object.h>
#include <vector>
#include <gui.h>

class Renderer {
public:
    Renderer();
    ~Renderer();

    void initialize();
    void render(Shader *shader, Object *object);
    void render(Shader *shader, std::vector<std::unique_ptr<Object>> &objects);
private:
    unsigned int VAO, VBO;
};

class GUIRenderer {
public:
    GUIRenderer();
    ~GUIRenderer();
    void initialize();
    void render(Shader *guiShader, Button &button);
    void render(Shader *guiShader, std::vector<Button> &buttons);
    void render(Shader *guiShader, std::string &text, float x, float y);
    void render(Shader *guiShader, std::vector<std::pair<std::string, glm::vec2>> &texts);
private:
    unsigned int VAO, VBO;
};

#endif // RENDERER_H