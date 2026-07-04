#include <object.h>

Object::Object(GLfloat mass, GLfloat momentOfInertia) : position(0.0f, 0.0f), velocity(0.0f, 0.0f), shape(POLYGON), rotation(0.0f), angularVelocity(0.0f) {
    this->mass = mass;
    this->momentOfInertia = momentOfInertia;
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

GLfloat Object::getMomentOfInertia() {
    return momentOfInertia;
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

glm::vec2 Object::getSize() {
    return size;
}

objectShape Object::getShape() {
    return shape;
}

void Object::setPosition(GLfloat x, GLfloat y) {
    if (y < -1.5f) y = -1.49999f;
    position = glm::vec2(x, y);
}

void Object::setVelocity(GLfloat x, GLfloat y) {
    velocity = glm::vec2(x, y);
}

void Object::setMass(GLfloat m) {
    if (m < 0) m = 0.00001f;
    mass = m;
}

void Object::setMomentOfInertia(GLfloat I) {
    if (I < 0) I = 0.00001f;
    momentOfInertia = I;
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

void Object::setSize(GLfloat width, GLfloat height) {
    if (width < 0) width = 0.00001f;
    if (height < 0) height = 0.00001f;
    if (width > 100.0f) width = 100.0f;
    if (height > 100.0f) height = 100.0f;
    size = glm::vec2(width, height);
}

void Object::setShape(objectShape shape) {
    this->shape = shape;
}