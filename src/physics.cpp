#include <physics.h>

#include <collider.h>
#include <iostream>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/norm.hpp>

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

void Physics::handleMovement(std::vector<Object*> &objects, GLfloat deltaTime) {
    for (auto *object : objects) {
        glm::vec2 newPos = object->getPosition() + object->getVelocity() * deltaTime;
        object->setPosition(newPos.x, newPos.y);
    }
}

void Physics::applyGravity(Object *object, GLfloat deltaTime) {
    auto v = object->getVelocity();
    v.y += gravity * deltaTime;
    object->setVelocity(v.x, v.y);
}

void Physics::applyGravity(std::vector<Object*> &objects, GLfloat deltaTime) {
    for (auto *object : objects) {
        applyGravity(object, deltaTime);
    }
}

void Physics::checkCollisions(std::vector<Object*> &objects) {
    collisions.clear();
    for (int i = 0; i < objects.size(); i++) {
        auto *object1 = objects[i];
        for (int j = i + 1; j < objects.size(); j++) {
            auto *object2 = objects[j];

            // Circle x Circle

            if (object1->getShape() == CIRCLE && object2->getShape() == CIRCLE) {
                CircleCollider *collider1 = static_cast<CircleCollider*>(object1->getCollider().get());
                CircleCollider *collider2 = static_cast<CircleCollider*>(object2->getCollider().get());
                glm::vec2 pos1 = object1->getPosition();
                glm::vec2 pos2 = object2->getPosition();
                float radiusSum = collider1->getRadius() + collider2->getRadius();
                if (glm::distance(pos1, pos2) < radiusSum) {
                    collisions.push_back({object1, object2, glm::normalize(pos2 - pos1), radiusSum - glm::distance(pos1, pos2)});
                }
            }

            // Polygon x Polygon

            if (object1->getShape() == POLYGON && object2->getShape() == POLYGON) {
                PolygonCollider *collider1 = static_cast<PolygonCollider*>(object1->getCollider().get());
                PolygonCollider *collider2 = static_cast<PolygonCollider*>(object2->getCollider().get());
                auto vertices1 = collider1->getWorldVertices(object1->getPosition());
                auto vertices2 = collider2->getWorldVertices(object2->getPosition());
                bool collided = true;
                for (size_t k = 0; k < vertices1.size(); k++) {
                    glm::vec2 edge = vertices1[(k+1) % vertices1.size()] - vertices1[k];
                    glm::vec2 axis = glm::vec2(-edge.y, edge.x);
                    axis = glm::normalize(axis);
                    GLfloat min1, max1, min2, max2;
                    projectPolygon(vertices1, axis, min1, max1);
                    projectPolygon(vertices2, axis, min2, max2);
                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        break;
                    }
                }
                if (collided) {
                    for (size_t k = 0; k < vertices2.size(); k++) {
                        glm::vec2 edge = vertices2[(k+1) % vertices2.size()] - vertices2[k];
                        glm::vec2 axis = glm::vec2(-edge.y, edge.x);
                        axis = glm::normalize(axis);

                        GLfloat min1, max1, min2, max2;
                        projectPolygon(vertices1, axis, min1, max1);
                        projectPolygon(vertices2, axis, min2, max2);
                        if (max1 <= min2 || max2 <= min1) {
                            collided = false;
                            break;
                        }
                    }
                }
                if (collided) {
                    collisions.push_back({object1, object2, glm::vec2(0.0f, 1.0f), 0.0f});
                }
            }

            // Circle x Polygon
            
            if (object1->getShape() == CIRCLE && object2->getShape() == POLYGON) {
                CircleCollider *collider1 = static_cast<CircleCollider*>(object1->getCollider().get());
                PolygonCollider *collider2 = static_cast<PolygonCollider*>(object2->getCollider().get());
                auto vertices = collider2->getWorldVertices(object2->getPosition());
                bool collided = true;
                for (size_t k = 0; k < vertices.size(); k++) {
                    glm::vec2 edge = vertices[(k+1) % vertices.size()] - vertices[k];
                    glm::vec2 axis = glm::vec2(-edge.y, edge.x);
                    axis = glm::normalize(axis);

                    GLfloat min1, max1, min2, max2;
                    projectCircle(object1->getPosition(), collider1->getRadius(), axis, min1, max1);
                    projectPolygon(vertices, axis, min2, max2);
                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        break;
                    }
                }
                if (collided) {
                    glm::vec2 closestVertex = vertices[0];
                    GLfloat closestDistSq = glm::length2(object1->getPosition() - closestVertex);
                    for (auto &vertex : vertices) {
                        GLfloat distSq = glm::length2(object1->getPosition() - vertex);
                        if (distSq < closestDistSq) {
                            closestDistSq = distSq;
                            closestVertex = vertex;
                        }
                    }
                    glm::vec2 axis = closestVertex - object1->getPosition();
                    axis = glm::normalize(axis);
                    GLfloat min1, max1, min2, max2;
                    projectCircle(object1->getPosition(), collider1->getRadius(), axis, min1, max1);
                    projectPolygon(vertices, axis, min2, max2);
                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        break;
                    }
                }
                if (collided) {
                    collisions.push_back({object1, object2, glm::vec2(0.0f, 1.0f), 0.0f});
                }
            }

            // Polygon x Circle

            if (object1->getShape() == POLYGON && object2->getShape() == CIRCLE) {
                CircleCollider *collider2 = static_cast<CircleCollider*>(object2->getCollider().get());
                PolygonCollider *collider1 = static_cast<PolygonCollider*>(object1->getCollider().get());
                auto vertices = collider1->getWorldVertices(object1->getPosition());
                bool collided = true;
                for (size_t k = 0; k < vertices.size(); k++) {
                    glm::vec2 edge = vertices[(k+1) % vertices.size()] - vertices[k];
                    glm::vec2 axis = glm::vec2(-edge.y, edge.x);
                    axis = glm::normalize(axis);

                    GLfloat min1, max1, min2, max2;
                    projectCircle(object2->getPosition(), collider2->getRadius(), axis, min1, max1);
                    projectPolygon(vertices, axis, min2, max2);
                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        break;
                    }
                }
                if (collided) {
                    glm::vec2 closestVertex = vertices[0];
                    GLfloat closestDistSq = glm::length2(object2->getPosition() - closestVertex);
                    for (auto &vertex : vertices) {
                        GLfloat distSq = glm::length2(object2->getPosition() - vertex);
                        if (distSq < closestDistSq) {
                            closestDistSq = distSq;
                            closestVertex = vertex;
                        }
                    }
                    glm::vec2 axis = closestVertex - object2->getPosition();
                    axis = glm::normalize(axis);
                    GLfloat min1, max1, min2, max2;
                    projectCircle(object1->getPosition(), collider2->getRadius(), axis, min1, max1);
                    projectPolygon(vertices, axis, min2, max2);
                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        break;
                    }
                }
                if (collided) {
                    collisions.push_back({object2, object1, glm::vec2(0.0f, 1.0f), 0.0f});
                }
            }
        }
    }
}

void Physics::setGravity(GLfloat g) {
    gravity = g;
}

void Physics::projectPolygon(const std::vector<glm::vec2> &vertices, const glm::vec2 &axis, GLfloat &min, GLfloat &max) {
    min = max = glm::dot(vertices[0], axis);
    for (size_t i = 1; i < vertices.size(); i++) {
        float projection = glm::dot(vertices[i], axis);
        if (projection < min) {
            min = projection;
        }
        if (projection > max) {
            max = projection;
        }
    }
}

void Physics::projectCircle(glm::vec2 center, GLfloat radius, glm::vec2 axis, GLfloat &min, GLfloat &max) {
    GLfloat c = glm::dot(center, axis);
    min = c - radius;
    max = c + radius;
}