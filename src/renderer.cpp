#include <renderer.h>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>

Renderer::Renderer() {

}

Renderer::~Renderer() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Renderer::initialize() {
    GLfloat vertices[] = {
        -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, 1.0f, 1.0f,
        -0.5f,  0.5f, 0.0f, 0.0f,

        0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f, 0.0f
    };
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Renderer::render(Shader *shader, Object *object) {
    shader->useShader();
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(object->getPosition().x, object->getPosition().y, 0.0f));
    model = glm::scale(model, glm::vec3(0.5f, 0.5f, 1.0f));
    model = glm::rotate(model, object->getRotation(), glm::vec3(0.0f, 0.0f, 1.0f));
    int modelLoc = glGetUniformLocation(shader->getShaderProgram(), "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glBindTexture(GL_TEXTURE_2D, object->texture.getTexture());
}

void Renderer::render(Shader *shader, std::vector<std::unique_ptr<Object>> &objects) {
    shader->useShader();
    for (auto &object : objects) {
        Object *objRef = object.get();
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(objRef->getPosition().x, objRef->getPosition().y, 0.0f));
        model = glm::scale(model, glm::vec3(0.5f, 0.5f, 1.0f));
        model = glm::rotate(model, object->getRotation(), glm::vec3(0.0f, 0.0f, 1.0f));
        int modelLoc = glGetUniformLocation(shader->getShaderProgram(), "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        glBindTexture(GL_TEXTURE_2D, object->texture.getTexture());

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }
}