#include <object.h>

Object::Object(GLfloat mass) : position(0.0f, 0.0f), velocity(0.0f, 0.0f), shape(POLYGON), rotation(0.0f) {
    this->mass = mass;
}

Object::~Object() {

}

glm::vec2 Object::getPosition() {
    return position;
}

glm::vec2 Object::getVelocity() {
    return velocity;
}

GLfloat Object::getMass() {
    return mass;
}

GLfloat Object::getRotation() {
    return rotation;
}

GLfloat Object::getAngularVelocity() {
    return angularVelocity;
}

std::unique_ptr<Collider>& Object::getCollider() {
    return collider;
}

objectShape Object::getShape() {
    return shape;
}

void Object::setPosition(GLfloat x, GLfloat y) {
    position = glm::vec2(x, y);
}

void Object::setVelocity(GLfloat x, GLfloat y) {
    velocity = glm::vec2(x, y);
}

void Object::setMass(GLfloat m) {
    mass = m;
}

void Object::setRotation(GLfloat r) {
    rotation = r;
}

void Object::setAngularVelocity(GLfloat w) {
    angularVelocity = w;
}

void Object::setCollider(std::unique_ptr<Collider> collider) {
    this->collider = std::move(collider);
}

void Object::setShape(objectShape shape) {
    this->shape = shape;
}