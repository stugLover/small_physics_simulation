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

struct Force {
    glm::vec2 force;
    glm::vec2 applicationPoint;
};

class Object {
public:
    Object(GLfloat mass = 1.0f, GLfloat momentOfInertia = 1.0f);
    ~Object();

    Texture texture;
    std::vector<Force> forces;

    glm::vec2 getPosition();
    glm::vec2 getVelocity();
    GLfloat getMass();
    GLfloat getMomentOfInertia();
    GLfloat getRotation();
    GLfloat getAngularVelocity();
    std::unique_ptr<Collider>& getCollider();
    glm::vec2 getSize();
    objectShape getShape();
    void setPosition(GLfloat x, GLfloat y);
    void setVelocity(GLfloat x, GLfloat y);
    void setMass(GLfloat m);
    void setMomentOfInertia(GLfloat I);
    void setRotation(GLfloat r);
    void setAngularVelocity(GLfloat w);
    void setCollider(std::unique_ptr<Collider> collider);
    void setSize(GLfloat width, GLfloat height);
    void setShape(objectShape shape);
private:
    glm::vec2 position;
    glm::vec2 velocity;
    GLfloat mass;
    GLfloat momentOfInertia;
    GLfloat rotation;
    GLfloat angularVelocity;
    std::unique_ptr<Collider> collider;
    glm::vec2 size;
    objectShape shape;
};

#endif // OBJECT_H