#ifndef PROGRAM_H
#define PROGRAM_H

#include "glad/glad.h"
#include "window.h"
#include "renderer.h"
#include "shader.h"
#include "physics.h"
#include <array>
#include <vector>
#include <glm/gtc/type_ptr.hpp>

enum ProgramState {
    MENU,
    RUNNING
};

class Program {
public:
    Program();
    ~Program();

    bool initialize();
    void run();
private:
    void processInput(GLfloat deltaTime);
    void update(GLfloat deltaTime);
    void render();

    std::array<bool, 1024> keys{};

    ProgramState state = MENU;

    Window window;
    Shader simShader;
    // Shader guiShader;
    Renderer renderer;
    Physics physics;

    std::vector<std::unique_ptr<Object>> objects;
};

#endif // PROGRAM_H