#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>
#include <vector>
#include <shader.h>
#include <object.h>

class Renderer {
public:
    Renderer();
    ~Renderer();

    void initialize();
    void render(Shader *shader, Object *object);
private:
    unsigned int VAO, VBO;
};

#endif // RENDERER_H