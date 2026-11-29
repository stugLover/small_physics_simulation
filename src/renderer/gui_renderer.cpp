#include "renderer.h"

GUIRenderer::GUIRenderer() {

}

GUIRenderer::~GUIRenderer() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void GUIRenderer::initialize() {
    GLfloat vertices[] = {
        0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 1.0f,

        1.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 0.0f, 1.0f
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

void GUIRenderer::render(Shader *guiShader, Button &button) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(button.position.x, button.position.y, 0.0f));
    model = glm::scale(model, glm::vec3(button.size.x, button.size.y, 1.0f));
    int modelLoc = glGetUniformLocation(guiShader->getShaderProgram(), "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    if (button.isHovered) {
        glBindTexture(GL_TEXTURE_2D, button.hoverTexture.getTexture());
    } else {
        glBindTexture(GL_TEXTURE_2D, button.normalTexture.getTexture());
    }

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void GUIRenderer::render(Shader *guiShader, std::vector<Button> &buttons) {
    guiShader->useShader();
    for (auto &button : buttons) {
        render(guiShader, button);
    }
}