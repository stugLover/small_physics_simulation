#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>
#include <vector>

class Renderer {
public:
    Renderer();
    ~Renderer();

    void initialize();
    void render();
private:
    unsigned int VAO, VBO;
};

#endif // RENDERER_H