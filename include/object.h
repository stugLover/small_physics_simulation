#ifndef OBJECT_H
#define OBJECT_H

#include <glm/glm.hpp>
#include <glad/glad.h>

class Object {
public:
    Object();
    ~Object();

    glm::vec2 getPosition();
    glm::vec2 getVelocity();
    void setPosition(GLfloat x, GLfloat y);
    void setVelocity(GLfloat x, GLfloat y);
private:
    glm::vec2 position;
    glm::vec2 velocity;
    GLfloat mass;
};

#endif // OBJECT_H