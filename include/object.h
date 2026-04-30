#ifndef OBJECT_H
#define OBJECT_H

#include <glm/glm.hpp>
#include <glad/glad.h>
#include <collider.h>
#include <memory>

#include "texture.h"

enum objectShape {
    CIRCLE,
    POLYGON
};

class Object {
public:
    Object();
    ~Object();

    Texture texture;

    glm::vec2 getPosition();
    glm::vec2 getVelocity();
    std::unique_ptr<Collider>& getCollider();
    objectShape getShape();
    void setPosition(GLfloat x, GLfloat y);
    void setVelocity(GLfloat x, GLfloat y);
    void setCollider(std::unique_ptr<Collider> collider);
    void setShape(objectShape shape);
private:
    glm::vec2 position;
    glm::vec2 velocity;
    GLfloat mass;
    std::unique_ptr<Collider> collider;
    objectShape shape;
};

#endif // OBJECT_H