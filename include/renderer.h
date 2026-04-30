#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>
#include <vector>
#include <shader.h>
#include <object.h>
#include <vector>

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

#endif // RENDERER_H