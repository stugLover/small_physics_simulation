#include <physics.h>

Physics::Physics() {

}

Physics::~Physics() {

}

void Physics::handleMovement(Object *object, GLfloat deltaTime) {
    auto p = object->getPosition();
    auto v = object->getVelocity();
    p += v * deltaTime;
    object->setPosition(p.x, p.y);
}

void Physics::applyGravity(Object *object, GLfloat deltaTime) {
    auto v = object->getVelocity();
    v.y += gravity * deltaTime;
    object->setVelocity(v.x, v.y);
}

void Physics::setGravity(GLfloat g) {
    gravity = g;
}