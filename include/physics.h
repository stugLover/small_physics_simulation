#ifndef PHYSICS_H
#define PHYSICS_H

#include <glad/glad.h>
#include <object.h>
#include <collider.h>
#include <vector>

struct CollisionInfo {
    Object *object1;
    Object *object2;
    glm::vec2 collisionNormal;
    GLfloat penetrationDepth;
    std::vector<glm::vec2> contactPoints;
};

class Physics {
public:
    Physics();
    ~Physics();

    std::vector<CollisionInfo> collisions;

    void update(std::vector<std::unique_ptr<Object>> &objects, GLfloat deltaTime);

    void handleForces(Object *object, GLfloat deltaTime);
    void handleForces(std::vector<Object*> &objects, GLfloat deltaTime);

    void handleMovement(Object *object, GLfloat deltaTime);
    void handleMovement(std::vector<Object*> &objects, GLfloat deltaTime);

    void checkCollisions(std::vector<Object*> &objects);
    void handleCollisions();

    void setGravity(glm::vec2 g = glm::vec2(0.0f, -9.80665f));
private:
    glm::vec2 gravity = glm::vec2(0.0f, -9.80665f);

    std::vector<Object*> objectRefs;

    void projectPolygon(const std::vector<glm::vec2> &vertices, const glm::vec2 &axis, GLfloat &min, GLfloat &max);
    void projectCircle(glm::vec2 center, GLfloat radius, glm::vec2 axis, GLfloat &min, GLfloat &max);

    bool segmentIntersect(const glm::vec2 &p1, const glm::vec2 &p2, const glm::vec2 &q1, const glm::vec2 &q2, glm::vec2 &intersection);
    bool pointInPolygon(const glm::vec2 &point, const std::vector<glm::vec2> &vertices);
    glm::vec2 closestPointOnSegment(const glm::vec2 &point, const glm::vec2 &a, const glm::vec2 &b);

    GLfloat cross(const glm::vec2 &a, const glm::vec2 &b);
    glm::vec2 cross(GLfloat s, const glm::vec2 &v);
};




#endif // PHYSICS_H