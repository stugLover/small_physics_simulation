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
    if (state == RUNNING) {
        renderer.render(&simShader, objects);
        guiRenderer.render(&guiShader, gui.simulationButtons);
    } else if (state == MENU) {
        guiRenderer.render(&guiShader, gui.menuButtons);
    }
}

void Program::tempFunction() {
    std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(10.0f, 1.0f));
    std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new PolygonCollider());
    std::vector<glm::vec2> vertices = {
        glm::vec2(-0.25f, -0.25f),
        glm::vec2(0.25f, -0.25f),
        glm::vec2(0.25f, 0.25f),
        glm::vec2(-0.25f, 0.25f)
    };
    obj->setSize(0.5f, 0.5f);
    collider->setVertices(vertices);
    obj->setCollider(std::move(collider));
    obj->texture.loadTexture("../assests/square.png");
    objects.push_back(std::move(obj));
}