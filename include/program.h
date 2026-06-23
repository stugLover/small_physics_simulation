#ifndef PROGRAM_H
#define PROGRAM_H

#include "glad/glad.h"
#include "window.h"
#include "renderer.h"
#include "shader.h"
#include "physics.h"
#include "gui.h"
#include <array>
#include <vector>
#include <glm/gtc/type_ptr.hpp>
#include <iomanip> // for std::setprecision

enum ProgramState {
    MENU,
    RUNNING,
    PAUSE0,
    PAUSE1
};

class Program {
public:
    Program();
    ~Program();

    bool initialize();
    void run();

    std::vector<bool> keys = std::vector<bool>(1024, false);
    glm::vec2 mousePosition;

    void setProgramState(ProgramState newState) {
        state = newState;
    }
private:
    void processInput(GLfloat deltaTime);
    void update(GLfloat deltaTime);
    void render();
    void readAndExecuteGUIInput();

    ProgramState state = MENU;

    Window window;
    Shader simShader;
    Shader guiShader;
    GUI gui;
    Renderer renderer;
    GUIRenderer guiRenderer;
    Physics physics;

    std::vector<std::unique_ptr<Object>> objects;
    std::vector<Object*> transparent_objs;
    std::vector<Object*> opaque_objs;

    void selectAndSetObjects();
};

#endif // PROGRAM_H