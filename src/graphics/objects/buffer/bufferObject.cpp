#include "bufferObject.h"

#include <iostream>
#include <GLFW/glfw3.h>

bufferObject::bufferObject(GLenum type):
    bufferType(type)
{
    glCreateBuffers(1, &ID);
}

bufferObject::~bufferObject()
{
    glDeleteBuffers(1, &ID);
}

void bufferObject::setBufferData(std::span<const std::byte> data) const
{
    glNamedBufferData(ID, data.size_bytes(), data.data(), bufferType);
}
