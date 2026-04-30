#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <window.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <renderer.h>
#include <physics.h>
#include <vector>
#include <memory>
#include <iomanip>

int main() {
    Shader shader;
    Renderer renderer;
    Physics physics;
    std::vector<std::unique_ptr<Object>> objects;

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    Window window(800, 600, "OpenGL Window");
    if (!window.initialize()) {
        std::cerr << "Failed to create window" << std::endl;
        return -1;
    }

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    for (int i = 0; i < 3; i++) {
        std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object());
        std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new CircleCollider());
        obj->setShape(CIRCLE);
        obj->setPosition(i * 1.0f -1.0f, 0.0f);
        collider->setRadius(0.25f);
        obj->setCollider(std::move(collider));
        obj->texture.loadTexture("../sekibankikafa.png");
        objects.push_back(std::move(obj));
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDisable(GL_DEPTH_TEST);

    shader.compileShader("../shaders/shader.vert", "../shaders/shader.frag");
    renderer.initialize();

    shader.useShader();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    int projectionLoc = glGetUniformLocation(shader.getShaderProgram(), "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
    int viewLoc = glGetUniformLocation(shader.getShaderProgram(), "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = glfwGetTime();
    
    while (!window.shouldClose())
    {
        window.pollEvents();

        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        objects[0]->setPosition(std::sin(glfwGetTime()), objects[0]->getPosition().y);

        for (auto collision : physics.collisions) {
            Object *obj1 = collision.object1;
            Object *obj2 = collision.object2;
            std::cout << std::setprecision(17) << collision.penetrationDepth << std::endl;
        }
        if (physics.collisions.empty()) std::cout << "NO COLLISION" << std::endl;
        physics.update(objects, deltaTime);

        renderer.render(&shader, objects);

        window.swapBuffers();
    }
    
    glfwTerminate();
    return 0;
}