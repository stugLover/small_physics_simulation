#include <physics.h>

#include <collider.h>
#include <iostream>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/norm.hpp>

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
                GLfloat r1 = collider1->getRadius();
                GLfloat r2 = collider2->getRadius();
                glm::vec2 delta = pos2 - pos1;
                GLfloat distance = glm::distance(pos1, pos2);
                GLfloat radiusSum = r1 + r2;
                if (distance < radiusSum) {
                    glm::vec2 normal;
                    if (glm::length2(delta) > 0.000001f) normal = glm::normalize(delta);
                    else normal = glm::vec2(1.0f, 0.0f);
                    glm::vec2 point1 = pos1 + normal * r1;
                    glm::vec2 point2 = pos2 - normal * r2;
                    glm::vec2 collisionPoint = (point1 + point2) * 0.5f;
                    collisions.push_back({object1, object2, normal, radiusSum - distance, collisionPoint});
                }
            }


            // Polygon x Polygon

            if (object1->getShape() == POLYGON && object2->getShape() == POLYGON) {
                PolygonCollider *collider1 = static_cast<PolygonCollider*>(object1->getCollider().get());
                PolygonCollider *collider2 = static_cast<PolygonCollider*>(object2->getCollider().get());
                auto vertices1 = collider1->getWorldVertices(object1->getPosition(), object1->getRotation());
                auto vertices2 = collider2->getWorldVertices(object2->getPosition(), object2->getRotation());
                bool collided = true;

                GLfloat minOverlap = std::numeric_limits<GLfloat>::max();
                glm::vec2 smallestAxis(0.0f);

                auto testAxis = [&](const glm::vec2 &axis) {
                    GLfloat min1, max1, min2, max2;
                    projectPolygon(vertices1, axis, min1, max1);
                    projectPolygon(vertices2, axis, min2, max2);

                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        return;
                    }

                    GLfloat overlap = std::min(max1, max2) - std::max(min1, min2);

                    if (overlap < minOverlap) {
                        minOverlap = overlap;
                        smallestAxis = axis;
                    }
                };

                for (size_t k = 0; k < vertices1.size(); k++) {
                    glm::vec2 edge = vertices1[(k+1) % vertices1.size()] - vertices1[k];
                    glm::vec2 axis = glm::vec2(-edge.y, edge.x);
                    axis = glm::normalize(axis);

                    testAxis(axis);
                    if (!collided) break;
                }
                if (collided) {
                    for (size_t k = 0; k < vertices2.size(); k++) {
                        glm::vec2 edge = vertices2[(k+1) % vertices2.size()] - vertices2[k];
                        glm::vec2 axis = glm::vec2(-edge.y, edge.x);
                        axis = glm::normalize(axis);

                        testAxis(axis);
                        if (!collided) break;
                    }
                }
                if (collided) {
                    glm::vec2 direction = object2->getPosition() - object1->getPosition();

                    if (glm::dot(direction, smallestAxis) < 0.0f) {
                        smallestAxis = -smallestAxis;
                    }

                    std::vector<glm::vec2> contactPoints;
                    for (const auto &vertex : vertices1) {
                        if (pointInPolygon(vertex, vertices2)) {
                            contactPoints.push_back(vertex);
                        }
                    }

                    for (const auto &vertex : vertices2) {
                        if (pointInPolygon(vertex, vertices1)) {
                            contactPoints.push_back(vertex);
                        }
                    }

                    glm::vec2 collisionPoint(0.0f);
                    if (!contactPoints.empty()) {
                        for (const auto &point : contactPoints) {
                            collisionPoint += point;
                        }
                        collisionPoint /= static_cast<float>(contactPoints.size());
                    }
                    else {
                        collisionPoint = object1->getPosition() + smallestAxis * (minOverlap * 0.5f);
                    }

                    collisions.push_back({object1, object2, smallestAxis, minOverlap, collisionPoint});
                }
            }


            // Circle x Polygon
            
            if (object1->getShape() == CIRCLE && object2->getShape() == POLYGON) {
                CircleCollider *collider1 = static_cast<CircleCollider*>(object1->getCollider().get());
                PolygonCollider *collider2 = static_cast<PolygonCollider*>(object2->getCollider().get());
                auto vertices = collider2->getWorldVertices(object2->getPosition(), object2->getRotation());
                bool collided = true;

                GLfloat minOverlap = std::numeric_limits<GLfloat>::max();
                glm::vec2 smallestAxis(0.0f);

                auto testAxis = [&](const glm::vec2 &axis) {
                    GLfloat min1, max1, min2, max2;
                    projectCircle(object1->getPosition(), collider1->getRadius(), axis, min1, max1);
                    projectPolygon(vertices, axis, min2, max2);

                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        return;
                    }

                    GLfloat overlap = std::min(max1, max2) - std::max(min1, min2);

                    if (overlap < minOverlap) {
                        minOverlap = overlap;
                        smallestAxis = axis;
                    }
                };

                for (size_t k = 0; k < vertices.size(); k++) {
                    glm::vec2 edge = vertices[(k+1) % vertices.size()] - vertices[k];
                    glm::vec2 axis = glm::vec2(-edge.y, edge.x);

                    if (glm::length2(axis) > 0.000001f) {
                        axis = glm::normalize(axis);
                        testAxis(axis);
                    }
                    if (!collided) break;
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

                    if (glm::length2(axis) > 0.000001f) {
                        axis = glm::normalize(axis);
                        testAxis(axis);
                    }
                }
                if (collided) {
                    glm::vec2 direction = object2->getPosition() - object1->getPosition();
                    if (glm::dot(direction, smallestAxis) < 0.0f) smallestAxis = -smallestAxis;

                    glm::vec2 contactPoint;
                    GLfloat minDistSq = std::numeric_limits<GLfloat>::max();
                    for (size_t k = 0; k < vertices.size(); k++) {
                        glm::vec2 a = vertices[k];
                        glm::vec2 b = vertices[(k+1) % vertices.size()];

                        glm::vec2 closest = closestPointOnSegment(object1->getPosition(), a, b);
                        GLfloat d = glm::length2(object1->getPosition() - closest);

                        if (d < minDistSq) {
                            minDistSq = d;
                            contactPoint = closest;
                        }
                    }
                    collisions.push_back({object1, object2, smallestAxis, minOverlap, contactPoint});
                }
            }


            // Polygon x Circle

            if (object1->getShape() == POLYGON && object2->getShape() == CIRCLE) {
                PolygonCollider *collider1 = static_cast<PolygonCollider*>(object1->getCollider().get());
                CircleCollider *collider2 = static_cast<CircleCollider*>(object2->getCollider().get());
                auto vertices = collider1->getWorldVertices(object1->getPosition(), object1->getRotation());
                bool collided = true;

                GLfloat minOverlap = std::numeric_limits<GLfloat>::max();
                glm::vec2 smallestAxis(0.0f);

                 auto testAxis = [&](const glm::vec2 &axis) {
                    GLfloat min1, max1, min2, max2;
                    projectPolygon(vertices, axis, min1, max1);
                    projectCircle(object2->getPosition(), collider2->getRadius(), axis, min2, max2);

                    if (max1 <= min2 || max2 <= min1) {
                        collided = false;
                        return;
                    }

                    GLfloat overlap = std::min(max1, max2) - std::max(min1, min2);

                    if (overlap < minOverlap) {
                        minOverlap = overlap;
                        smallestAxis = axis;
                    }
                };
                
                for (size_t k = 0; k < vertices.size(); k++) {
                    glm::vec2 edge = vertices[(k+1) % vertices.size()] - vertices[k];
                    glm::vec2 axis = glm::vec2(-edge.y, edge.x);

                    if (glm::length2(axis) > 0.000001f) {
                        axis = glm::normalize(axis);
                        testAxis(axis);
                    }
                    if (!collided) break;
                }
                if (collided) {
                    glm::vec2 closestVertex = vertices[0];
                    GLfloat closestDistanceSq = glm::length2(object2->getPosition() - closestVertex);
                    for (auto &vertex : vertices) {
                        GLfloat distSq = glm::length2(object2->getPosition() - vertex);
                        if (distSq < closestDistanceSq) {
                            closestDistanceSq = distSq;
                            closestVertex = vertex;
                        }
                    }
                    glm::vec2 axis = closestVertex - object2->getPosition();
                    if (glm::length2(axis) > 0.000001f) {
                        axis = glm::normalize(axis);
                        testAxis(axis);
                    }
                }
                if (collided) {
                    glm::vec2 direction = object2->getPosition() - object1->getPosition();
                    if (glm::dot(direction, smallestAxis) < 0.0f) smallestAxis = -smallestAxis;

                    glm::vec2 contactPoint;
                    GLfloat minDistSq = std::numeric_limits<GLfloat>::max();
                    for (size_t k = 0; k < vertices.size(); k++) {
                        glm::vec2 a = vertices[k];
                        glm::vec2 b = vertices[(k+1) % vertices.size()];

                        glm::vec2 closest = closestPointOnSegment(object2->getPosition(), a, b);
                        GLfloat d = glm::length2(object2->getPosition() - closest);
                        if (d < minDistSq) {
                            minDistSq = d;
                            contactPoint = closest;
                        }
                    } 
                    collisions.push_back({object1, object2, smallestAxis, minOverlap, contactPoint});
                }
            }
        }
    }
}

void Physics::handleCollisions() {
    for (const auto &collision : collisions) {
        auto obj1 = collision.object1;
        auto obj2 = collision.object2;

        glm::vec2 normal = collision.collisionNormal;
        GLfloat depth = collision.penetrationDepth;

        GLfloat invMass1, invMass2;

        if (obj1->getMass() == 0) invMass1 = 0;
        else invMass1 = 1.0f / obj1->getMass();
        if (obj2->getMass() == 0) invMass2 = 0;
        else invMass2 = 1.0f / obj2->getMass();

        GLfloat totalInvMass = invMass1 + invMass2;
        if (totalInvMass == 0) continue;

        GLfloat invInertia1, invInertia2;

        if (obj1->getMomentOfInertia() == 0) invInertia1 = 0;
        else invInertia1 = 1.0f / obj1->getMomentOfInertia();
        if (obj2->getMomentOfInertia() == 0) invInertia2 = 0;
        else invInertia2 = 1.0f / obj2->getMomentOfInertia();


        // Position Correction

        glm::vec2 correction = normal * depth;

        obj1->setPosition(obj1->getPosition().x - (correction.x * (invMass1 / totalInvMass)), obj1->getPosition().y - (correction.y * (invMass1 / totalInvMass)));
        obj2->setPosition(obj2->getPosition().x + (correction.x * (invMass2 / totalInvMass)), obj2->getPosition().y + (correction.y * (invMass2 / totalInvMass)));


        // Momentum Conservation

        glm::vec2 v1 = obj1->getVelocity();
        glm::vec2 v2 = obj2->getVelocity();

        GLfloat w1 = obj1->getAngularVelocity();
        GLfloat w2 = obj2->getAngularVelocity();

        glm::vec2 r1 = collision.collisionPoint - obj1->getPosition();
        glm::vec2 r2 = collision.collisionPoint - obj2->getPosition();

        glm::vec2 relativeVelocity = (v2 + cross(w2, r2)) - (v1 + cross(w1, r1));

        GLfloat velocityAlongNormal = glm::dot(relativeVelocity, normal);

        if (velocityAlongNormal > 0.0f) continue;

        GLfloat restitution = 0.991f;

        GLfloat j = -(1.0f + restitution) * velocityAlongNormal;
        GLfloat r1CrossN = cross(r1, normal);
        GLfloat r2CrossN = cross(r2, normal);
        GLfloat denominator = totalInvMass + (r1CrossN * r1CrossN) * invInertia1 + (r2CrossN * r2CrossN) * invInertia2;
        j /= totalInvMass;

        glm::vec2 impulse = j * normal;

        v1 -= invMass1 * impulse;
        v2 += invMass2 * impulse;

        w1 -= invInertia1 * cross(r1, impulse);
        w2 += invInertia2 * cross(r2, impulse);

        obj1->setVelocity(v1.x, v1.y);
        obj2->setVelocity(v2.x, v2.y);
        
        obj1->setAngularVelocity(w1);
        obj2->setAngularVelocity(w2);
    }
}

void Physics::setGravity(glm::vec2 g) {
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

bool Physics::pointInPolygon(const glm::vec2 &point, const std::vector<glm::vec2> &vertices) {
    bool inside = false;

    for (size_t i = 0, j = vertices.size() - 1; i < vertices.size(); j = i++) {
        glm::vec2 vi = vertices[i];
        glm::vec2 vj = vertices[j];

        bool intersect = ((vi.y > point.y) != (vj.y > point.y)) &&
                         (point.x < (vj.x - vi.x) * (point.y - vi.y) / (vj.y - vi.y) + vi.x);

        if (intersect) inside = !inside;
    }

    return inside;
}

glm::vec2 Physics::closestPointOnSegment(const glm::vec2 &point, const glm::vec2 &a, const glm::vec2 &b) {
    glm::vec2 ab = b - a;
    GLfloat t = glm::dot(point - a, ab) / glm::dot(ab, ab);
    t = std::max(0.0f, std::min(1.0f, t));
    return a + t * ab;
}

GLfloat Physics::cross(const glm::vec2 &a, const glm::vec2 &b) {
    return a.x * b.x - a.y * b.x;
}

glm::vec2 Physics::cross(GLfloat s, const glm::vec2 &v) {
    return glm::vec2(-s * v.y, s * v.x);
}