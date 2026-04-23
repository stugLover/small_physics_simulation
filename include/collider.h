#ifndef COLLIDER_H
#define COLLIDER_H

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

class Collider {
public:
    Collider();
    virtual ~Collider() = default;

    virtual std::vector<glm::vec2> getLocalVertices() = 0;
    virtual std::vector<glm::vec2> getWorldVertices(glm::vec2 position) = 0;

    virtual void setVertices(const std::vector<glm::vec2>& vertices) = 0;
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