//
// Created by plutonium on 18. 12. 2026.
//

#include "textureObject.h"


textureObject::textureObject(GLsizei w, GLsizei h) {create(w,h);}

textureObject::~textureObject()
{
    glDeleteTextures(1, &ID);
}

void textureObject::create(GLsizei w, GLsizei h) {
    width = w;
    height = h;
    glCreateTextures(TYPE, 1, &ID);
    glTextureStorage2D(ID, 1, GL_RGB8, w,h);
    //when assigning data : glTextureSubImage2D(ID, 0, 0,0, w, h, GL_RGB, GL_UNSIGNED_BYTE, ptr)
    glTextureParameteri(ID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
}


void textureObject::resize(GLsizei w, GLsizei h)
{

    glDeleteTextures(1, &ID);
    create(w,h);

}