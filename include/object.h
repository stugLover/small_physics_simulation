#ifdef OBJECT_H
#define OBJECT_H

class Object {
public:
    Object();
    ~Object();

    void setPosition(float x, float y);
private:
    float pos_X;
    float pos_Y;

    int VBO;
    int VAO;
}

#endif // OBJECT_H