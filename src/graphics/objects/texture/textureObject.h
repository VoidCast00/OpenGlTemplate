
#ifndef OPENGLTEMPLATE_TEXTUREOBJECT_H
#define OPENGLTEMPLATE_TEXTUREOBJECT_H

#include "graphics/objects/GLObject.h"
#include <glad/glad.h>
class textureObject : public GLObject
{
private:
    constexpr static GLenum TYPE = GL_TEXTURE_2D;
    void create(GLsizei w, GLsizei h);
    GLsizei width{};
    GLsizei height{};
public:
    textureObject(GLsizei w, GLsizei h);
    ~textureObject();
    void resize(GLsizei w, GLsizei h);
};


#endif //OPENGLTEMPLATE_TEXTUREOBJECT_H
