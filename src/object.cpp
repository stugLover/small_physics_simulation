#include <object.h>

Object::Object() : position(0.0f, 0.0f), velocity(0.0f, 0.0f), mass(1.0f) , shape(POLYGON) {

}

Object::~Object() {

}

glm::vec2 Object::getPosition() {
    return position;
}

glm::vec2 Object::getVelocity() {
    return velocity;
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

void Object::setCollider(std::unique_ptr<Collider> collider) {
    this->collider = std::move(collider);
}

void Object::setShape(objectShape shape) {
    this->shape = shape;
}