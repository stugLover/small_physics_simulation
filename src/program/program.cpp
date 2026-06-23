#include "program.h"

Program::Program() : window(800, 600, "OpenGL Window") {

}

Program::~Program() {

}

void Program::run() {
    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = glfwGetTime();
    while (!window.shouldClose()) {
        window.pollEvents();
        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(deltaTime);
        readAndExecuteGUIInput();
        selectAndSetObjects();
        update(deltaTime);
        render();
        window.swapBuffers();
    }
    glfwTerminate();
}

void Program::update(GLfloat deltaTime) {
    if (state == RUNNING) {
        physics.update(objects, deltaTime);
    }
}

void Program::render() {
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (state == MENU) {
        guiRenderer.render(&guiShader, gui.menuButtons);
    } else {
        for (auto &obj : objects) {
            if (obj->getShape() == POLYGON && obj->getCollider()->getLocalVertices().size() == 4) {
                opaque_objs.push_back(obj.get());
            }
            else {
                transparent_objs.push_back(obj.get());
            }
        }
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);
        renderer.render(&simShader, opaque_objs);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        renderer.render(&simShader, transparent_objs);
        glDepthMask(GL_TRUE);

        guiRenderer.render(&guiShader, gui.simulationButtons);
        opaque_objs.clear();
        transparent_objs.clear();
    }
}

void Program::selectAndSetObjects() {
    if (state == PAUSE1) {
        int x;
        if (objects.size() < 1) NULL;
        else {
            std::cout << "Select the object: ";
            std::cin >> x;
            GLfloat v_x;
            GLfloat v_y;
            std::cout << "Set Objects Velocity x: ";
            std::cin >> v_x;
            std::cout << "Set Objects Velocity y: ";
            std::cin >> v_y;
            objects[x]->setVelocity(v_x, v_y);
        }
        state = PAUSE0;
    }
}