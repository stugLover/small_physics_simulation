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

int main() {
    Shader shader;
    Renderer renderer;
    Physics physics;
    std::vector<Object*> objects;
    std::vector<Object*> circularObjects;
    for (int i = 0; i < 3; i++) {
        Object *obj = new Object();
        std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new PolygonCollider());
        std::vector<glm::vec2> vertices = {
            glm::vec2(-0.25f, -0.25f),
            glm::vec2(0.25f, -0.25f),
            glm::vec2(0.25f, 0.25f),
            glm::vec2(-0.25f, 0.25f)
        };
        obj->setPosition(i * 1.0f -1.0f, 0.0f);
        collider->setVertices(vertices);
        obj->setCollider(std::move(collider));
        objects.push_back(obj);
    }
    for (int i = 0; i < 3; i++) {
        Object *obj = new Object();
        std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new CircleCollider());
        obj->setShape(CIRCLE);
        obj->setPosition(i * 1.0f -1.0f, 1.0f);
        collider->setRadius(0.25f);
        obj->setCollider(std::move(collider));
        objects.push_back(obj);
    }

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

    glEnable(GL_DEPTH_TEST);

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

    physics.setGravity(-2.0f);
    
    while (!window.shouldClose())
    {
        window.pollEvents();

        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        objects[0]->setPosition(objects[0]->getPosition().x, std::sin(glfwGetTime()));

        physics.checkCollisions(objects);
        physics.handleMovement(objects, deltaTime);
        /*physics.applyGravity(objects, deltaTime);
        for (auto obj : objects) {
            if (obj->getPosition().y < -1.0f) {
                obj->setPosition(obj->getPosition().x, 7.0f);
                obj->setVelocity(0.0f, 0.0f);
            }
        }*/
        for (auto collision : physics.collisions) {
            std::cout << "Collision detected between objects at positions (" << collision.object1->getPosition().x << ", " << collision.object1->getPosition().y << ") and (" << collision.object2->getPosition().x << ", " << collision.object2->getPosition().y << ")" << std::endl;
        }

        renderer.render(&shader, objects);

        window.swapBuffers();
    }
    
    glfwTerminate();
    return 0;
}