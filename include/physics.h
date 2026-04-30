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
};

class Physics {
public:
    Physics();
    ~Physics();

    std::vector<CollisionInfo> collisions;

    void update(std::vector<std::unique_ptr<Object>> &objects, GLfloat deltaTime);

    void handleMovement(Object *object, GLfloat deltaTime);
    void handleMovement(std::vector<Object*> &objects, GLfloat deltaTime);
    void applyGravity(Object *object, GLfloat deltaTime);
    void applyGravity(std::vector<Object*> &objects, GLfloat deltaTime);

    void checkCollisions(std::vector<Object*> &objects);

    void setGravity(GLfloat g = -9.80665f);
private:
    GLfloat gravity = -9.80665f;

    std::vector<Object*> objectRefs;

    void projectPolygon(const std::vector<glm::vec2> &vertices, const glm::vec2 &axis, GLfloat &min, GLfloat &max);
    void projectCircle(glm::vec2 center, GLfloat radius, glm::vec2 axis, GLfloat &min, GLfloat &max);
};




#endif // PHYSICS_H