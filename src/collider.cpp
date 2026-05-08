#include <collider.h>

Collider::Collider() {

}

PolygonCollider::PolygonCollider() : Collider() {

}

PolygonCollider::~PolygonCollider() {

}

std::vector<glm::vec2> PolygonCollider::getLocalVertices() {
    return vertices;
}

std::vector<glm::vec2> PolygonCollider::getWorldVertices(glm::vec2 position, GLfloat rotation) {
    std::vector<glm::vec2> worldVertices;
    for (auto vertex : vertices) {
        glm::vec2 rotatedVertex = glm::rotate(vertex, rotation);
        worldVertices.push_back(rotatedVertex + position);
    }
    return worldVertices;
}

void PolygonCollider::setVertices(const std::vector<glm::vec2>& vertices) {
    this->vertices = vertices;
}

CircleCollider::CircleCollider() : Collider() {

}

CircleCollider::~CircleCollider() {

}

GLfloat CircleCollider::getRadius() {
    return radius;
}

void CircleCollider::setRadius(GLfloat radius) {
    this->radius = radius;
}