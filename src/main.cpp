#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <window.h>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <renderer.h>
#include <physics.h>
#include <vector>
#include <memory>
#include <iomanip> // for std::setprecision
#include <program.h>

int main() {
    /*Shader shader;
    Renderer renderer;
    Physics physics;
    std::vector<std::unique_ptr<Object>> objects;*/
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    Program program;
    if (!program.initialize()) {
        std::cerr << "Failed to initialize program" << std::endl;
        return -1;
    }

    program.run();

    /*Window window(800, 600, "OpenGL Window");
    if (!window.initialize()) {
        std::cerr << "Failed to create window" << std::endl;
        return -1;
    }

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    for (int i = 0; i < 4; i++) {
        std::unique_ptr<Object> obj = std::unique_ptr<Object>(new Object(10.0f));
        std::unique_ptr<Collider> collider = std::unique_ptr<Collider>(new PolygonCollider());
        obj->setPosition(i * 1.0f -1.5f, 0.0f);
        std::vector<glm::vec2> colliderVertices = {
        glm::vec2(0.25, 0.25f), glm::vec2(0.25f, -0.25f),
        glm::vec2(-0.25f, 0.25f), glm::vec2(-0.25f, -0.25f)
        };
        collider->setVertices(colliderVertices);
        obj->setCollider(std::move(collider));
        obj->texture.loadTexture("../crate_0.png");
        objects.push_back(std::move(obj));
    }

    objects[0]->setMass(0.0f);
    objects[0]->setMomentOfInertia(0.0f);
    objects[1]->setMass(1.0f);
    objects[2]->setMass(10000.0f);
    objects[3]->setMass(0.0f);
    objects[3]->setMomentOfInertia(0.0f);
    objects.pop_back();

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
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -5.0f));
    int viewLoc = glGetUniformLocation(shader.getShaderProgram(), "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = glfwGetTime();

    physics.setGravity(glm::vec2(0.0f));

    objects[2]->setVelocity(-0.2f, 0.0f);

    size_t count = 0;
    
    while (!window.shouldClose())
    {
        window.pollEvents();

        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 

        physics.update(objects, deltaTime);
        
        if (physics.collisions.size() > 0) {
            std::cout << "Total Collisions: " << ++count << std::endl; 
        }

        renderer.render(&shader, objects);

        window.swapBuffers();
    }*/
    
    glfwTerminate();
    return 0;
}