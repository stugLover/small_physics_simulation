#include "physics.h"

#include <iomanip>

void Physics::handleCollisions() {
    for (const auto &collision : collisions) {
        auto obj1 = collision.object1;
        auto obj2 = collision.object2;

        glm::vec2 normal = collision.collisionNormal;
        GLfloat depth = collision.penetrationDepth;
        std::vector<glm::vec2> contactPoints = collision.contactPoints;
        if (contactPoints.empty()) continue;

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

        glm::vec2 averageContactPoint{0.0f};
        for (const auto &contactPoint : contactPoints) {
            averageContactPoint += contactPoint;
        }
        averageContactPoint /= static_cast<GLfloat>(contactPoints.size());


        // Momentum Conservation

        glm::vec2 v1 = obj1->getVelocity();
        glm::vec2 v2 = obj2->getVelocity();

        GLfloat w1 = obj1->getAngularVelocity();
        GLfloat w2 = obj2->getAngularVelocity();

        glm::vec2 relativeVelocity = (v2 + cross(w2, averageContactPoint - obj2->getPosition())) - (v1 + cross(w1, averageContactPoint - obj1->getPosition()));

        GLfloat velocityAlongNormal = glm::dot(relativeVelocity, normal);

        if (velocityAlongNormal > 0.0f) continue;

        GLfloat restitution = 1.0f;

        GLfloat j = -(1.0f + restitution) * velocityAlongNormal;
        j /= totalInvMass + (invInertia1 * glm::dot(cross(averageContactPoint - obj1->getPosition(), normal), cross(averageContactPoint - obj1->getPosition(), normal))) + (invInertia2 * glm::dot(cross(averageContactPoint - obj2->getPosition(), normal), cross(averageContactPoint - obj2->getPosition(), normal)));

        glm::vec2 impulse = j * normal;

        v1 -= invMass1 * impulse;
        v2 += invMass2 * impulse;

        w1 -= invInertia1 * cross(averageContactPoint - obj1->getPosition(), impulse);
        w2 += invInertia2 * cross(averageContactPoint - obj2->getPosition(), impulse);

        obj1->setVelocity(v1.x, v1.y);
        obj2->setVelocity(v2.x, v2.y);
        
        obj1->setAngularVelocity(w1);
        obj2->setAngularVelocity(w2);


        // Position Correction

        glm::vec2 correction = normal * depth;

        obj1->setPosition(obj1->getPosition().x - (correction.x * (invMass1 / totalInvMass)), obj1->getPosition().y - (correction.y * (invMass1 / totalInvMass)));
        obj2->setPosition(obj2->getPosition().x + (correction.x * (invMass2 / totalInvMass)), obj2->getPosition().y + (correction.y * (invMass2 / totalInvMass)));
    }
}