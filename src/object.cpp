#include <object.h>

Object::Object() : position(0.0f, 0.0f), velocity(0.0f, 0.0f), mass(1.0f) {

}

Object::~Object() {

}

glm::vec2 Object::getPosition() {
    return position;
}

glm::vec2 Object::getVelocity() {
    return velocity;
}

void Object::setPosition(float x, float y) {
    position = glm::vec2(x, y);
}

void Object::setVelocity(float x, float y) {
    velocity = glm::vec2(x, y);
}