#include "texture.h"

#include "lodepng.h"

Texture::Texture() {
    
}

Texture::~Texture() {

}

void Texture::loadTexture(std::string imageAdress) {
    std::vector<unsigned char> image;
    unsigned error = lodepng::decode(image, width, height, imageAdress);

    if (error) {
        std::cout << "Error while loading the image: " << error << std::endl;
    }

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image.data());

    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
}

GLuint Texture::getTexture() {
    return texture;
}