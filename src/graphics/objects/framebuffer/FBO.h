#ifndef OPENGLTEMPLATE_FBO_H
#define OPENGLTEMPLATE_FBO_H

#include<glad/glad.h>
#include "graphics/objects/GLObject.h"
#include "graphics/objects/texture/textureObject.h"

//@todo update to Direct State Access

//Frame Buffer Object =============================


class FBO : GLObject
{
private:
    textureObject texture_object;

public:
    FBO();
    ~FBO();

    void resize( int width,int height);
    void generateTexture() const;
    void Bind() const;
    GLuint getTextureID();
    void Unbind() const;
};


#endif //OPENGLTEMPLATE_FBO_H
