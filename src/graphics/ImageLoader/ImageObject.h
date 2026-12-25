#ifndef OPENGLTEMPLATE_ImageObject_H
#define OPENGLTEMPLATE_ImageObject_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include "graphics/objects/GLObject.h"

class ImageObject final : public GLObject
{
public:
    explicit ImageObject(const std::string& filePath); // prevents implicit convertion
    ~ImageObject();
    void bind() const;
private:
    constexpr static GLenum TYPE = GL_TEXTURE_2D;
    GLsizei width{};
    GLsizei height{};

};


#endif //OPENGLTEMPLATE_ImageObject_H
