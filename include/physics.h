#ifndef PHYSICS_H
#define PHYSICS_H

#include <glad/glad.h>
#include <object.h>

class Physics {
public:
    Physics();
    ~Physics();

    void handleMovement(Object *object, GLfloat deltaTime);
    void applyGravity(Object *object, GLfloat deltaTime);

    void setGravity(GLfloat g);
private:
    GLfloat gravity = -9.81f;
};




#endif // PHYSICS_H