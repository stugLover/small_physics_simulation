#ifndef COLLIDER_H
#define COLLIDER_H

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

class Collider {
public:
    Collider();
    virtual ~Collider() = default;

    virtual std::vector<glm::vec2> getLocalVertices() {};
    virtual std::vector<glm::vec2> getWorldVertices(glm::vec2 position) {};

    virtual void setVertices(const std::vector<glm::vec2>& vertices) {};
    virtual void setRadius(GLfloat radius) {};
};

class PolygonCollider : public Collider {
public:
    PolygonCollider();
    ~PolygonCollider();

    std::vector<glm::vec2> getLocalVertices();
    std::vector<glm::vec2> getWorldVertices(glm::vec2 position);
    void setVertices(const std::vector<glm::vec2>& vertices);
private:
    std::vector<glm::vec2> vertices;
};

class CircleCollider : public Collider {
public:
    CircleCollider();
    ~CircleCollider();

    GLfloat getRadius();
    void setRadius(GLfloat radius);
private:
    GLfloat radius;
};

#endif // COLLIDER_H