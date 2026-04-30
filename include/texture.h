#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad/glad.h"
#include <vector>
#include <iostream>

class Texture {
public:
    Texture();
    ~Texture();

    void loadTexture(std::string imageAdress);
    GLuint getTexture();
private:
    GLuint texture;
    unsigned int width;
    unsigned int height;
};

#endif // TEXTURE_H