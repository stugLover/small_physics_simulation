#include "physics.h"

void Physics::handleForces(Object *object, GLfloat deltaTime) {
    glm::vec2 netForce(0.0f);
    GLfloat netTorque = 0.0f;
    for (size_t i = 0; i < object->forces.size(); ++i) {
        glm::vec2 F = object->forces[i].force;
        netForce += F;
        glm::vec2 r = object->forces[i].applicationPoint - object->getPosition();
        netTorque += cross(r, F);
    }

    GLfloat m = object->getMass();
    GLfloat I = object->getMomentOfInertia();

    if (m != 0) {
        glm::vec2 acceleration = (1 / m) * netForce;
        glm::vec2 newVelocity = object->getVelocity();
        newVelocity += acceleration * deltaTime;
        object->setVelocity(newVelocity.x, newVelocity.y);
    }

    if (I != 0) {
        GLfloat angularAcceleration = (1 / I) * netTorque;
        GLfloat newAngularVelocity = object->getAngularVelocity();
        newAngularVelocity += angularAcceleration * deltaTime;
        object->setAngularVelocity(newAngularVelocity);
    }

    object->forces.clear();
}

void Physics::handleForces(std::vector<Object*> &objects, GLfloat deltaTime) {
    for (auto *object : objects) {
        handleForces(object, deltaTime);
    }
}

void Physics::handleMovement(Object *object, GLfloat deltaTime) {
    auto p = object->getPosition();
    auto v = object->getVelocity();
    auto r = object->getRotation();
    auto w = object->getAngularVelocity();
    p += v * deltaTime;
    r += w * deltaTime;
    r = std::fmod(r, 2.0f * 3.1415927f);
    object->setPosition(p.x, p.y);
    object->setRotation(r);
}

void Physics::handleMovement(std::vector<Object*> &objects, GLfloat deltaTime) {
    for (auto *object : objects) {
        handleMovement(object, deltaTime);
    }
}