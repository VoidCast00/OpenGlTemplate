#ifndef OPENGLTEMPLATE_RENDERER_H
#define OPENGLTEMPLATE_RENDERER_H

#include "graphics/objects/vertexArray/VAO.h"
#include <vector>
#include <GLFW/glfw3.h>
#include "util/vertex.h"
#include "graphics/objects/framebuffer/FBO.h"
#include "graphics/objects/buffer/bufferObject.h"
#include "util/non_copyable.h"
class Renderer : non_copyable
{

public:
    static constexpr GLenum drawType = GL_STATIC_DRAW;
    Renderer();
    ~Renderer();
    void allocateMem(size_t sizeV, size_t sizeI);

    void DrawElements() const;
    std::vector<Vertex> vertices{};
    std::vector<GLuint> indices{};
    ScreenVertex screenVertices[6] = {
    {-1.0f,  1.0f,  0.0f, 1.0f},
    {-1.0f, -1.0f,  0.0f, 0.0f},
    {1.0f, -1.0f,  1.0f, 0.0f},

    {-1.0f,  1.0f,  0.0f, 1.0f},
    {1.0f, -1.0f,  1.0f, 0.0f},
    {1.0f,  1.0f,  1.0f, 1.0f}
    };



    //@todo getter for IDs  and move them into private
    FBO fbo;
    VAO screenVAO;


private:
    bufferObject screenVBO;

    bufferObject vbo;
    bufferObject ebo;

    VAO vao;



    //EBO screenEBO;

};


#endif //OPENGLTEMPLATE_RENDERER_H
