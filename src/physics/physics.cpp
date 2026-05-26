#include <physics.h>

#include <collider.h>
#include <iostream>

Physics::Physics() {

}

Physics::~Physics() {

}

void Physics::update(std::vector<std::unique_ptr<Object>> &objects, GLfloat deltaTime) {
    objectRefs.clear();
    objectRefs.reserve(objects.size());
    for (auto &obj : objects) {
        objectRefs.push_back(obj.get());
    }
    handleForces(objectRefs, deltaTime);
    handleMovement(objectRefs, deltaTime);
    checkCollisions(objectRefs);
    handleCollisions();
}

void Physics::setGravity(glm::vec2 g) {
    gravity = g;
}

GLfloat Physics::cross(const glm::vec2 &a, const glm::vec2 &b) {
    return a.x * b.y - a.y * b.x;
}

glm::vec2 Physics::cross(GLfloat s, const glm::vec2 &v) {
    return glm::vec2(-s * v.y, s * v.x);
}