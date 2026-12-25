#include "graphics/ImageLoader/ImageObject.h"


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

ImageObject::ImageObject(const std::string& filePath) {
    unsigned char* imageData = nullptr;
    int channels = 0;

    glCreateTextures(TYPE, 1, &ID);
    bind();
    //set the texture wrapping parameters
    glTextureParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);  // set texture warping method
    glTextureParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    //https://learnopengl.com/Getting-started/Textures
    glTextureParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // what typo of filter to use when scaling up and..
    glTextureParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);               // when scaling down

    imageData = stbi_load(filePath.c_str(), &width, &height, &channels,0);

    if (!imageData){
        stbi_image_free(imageData);
        throw std::runtime_error("failed to load image");
    }

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width , height, 0, GL_RGB, GL_UNSIGNED_BYTE, imageData);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(imageData);
};

ImageObject::~ImageObject() {
    glDeleteTextures(1, &ID);
};

void ImageObject::bind() const {
    glBindTexture(GL_TEXTURE_2D, ID);
}




