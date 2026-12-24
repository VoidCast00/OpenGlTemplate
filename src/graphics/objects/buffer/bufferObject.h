#ifndef OPENGLTEMPLATE_BUFFEROBJECT_H
#define OPENGLTEMPLATE_BUFFEROBJECT_H


#include <cstddef>
#include <span>
#include <glad/glad.h>

#include "graphics/objects/GLObject.h"

class bufferObject : public GLObject
{
private:
    GLenum bufferType;
protected:

public:
    void setBufferData(std::span<const std::byte> data) const;

    explicit bufferObject(GLenum type); // avoids > bufferObject = ..data.. so no automatic conversion
    ~bufferObject();

};



#endif //OPENGLTEMPLATE_BUFFEROBJECT_H
