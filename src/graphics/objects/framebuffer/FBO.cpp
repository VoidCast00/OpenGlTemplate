#include "graphics/objects/framebuffer/FBO.h"

#include <stdexcept>
//Frame Buffer Object =============================

FBO::FBO():
    texture_object(1,1) //wait for instant resize after the window is created and correct size is set
{
    glCreateFramebuffers(1, &ID);
};



void FBO::generateTexture() const {
    Bind();

    glNamedFramebufferTexture(ID,GL_COLOR_ATTACHMENT0, texture_object.getID(), 0);
    Unbind();
}

void FBO::Bind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, ID);
}

void FBO::Unbind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLuint FBO::getTextureID()
{
    return texture_object.getID();
}


FBO::~FBO()
{
    glDeleteFramebuffers(1, &ID);
}

void FBO::resize(int width, int height)
{
    texture_object.resize(width,height);
    glNamedFramebufferTexture(ID,GL_COLOR_ATTACHMENT0 ,getTextureID(),0);

    if (glCheckNamedFramebufferStatus(ID, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        throw std::runtime_error("FBO incomplete after resize");
    }

}
