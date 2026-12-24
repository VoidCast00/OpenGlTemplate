#include "graphics/rendering/renderer/Renderer.h"
#include <cstddef>


Renderer::Renderer():
    screenVBO(drawType),
    vbo(drawType),
    ebo(drawType)
{

    //generate all of the buffers
    //===========================//
    screenVAO.init();
    vao.init();



    vertices = {
        // positions                          // colors           // texture coords
        {0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f}, // top right
        {0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f}, // bottom right
        {-0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f}, // bottom left
        {-0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f}  // top left
    };
    indices = {
        0, 1, 3, // first triangle
        1, 2, 3  // second triangle
    };


    allocateMem(100,200);

    static_assert(std::is_standard_layout_v<Vertex>); // a static compile-time chek that Vertex has simple predictable memory layout so offset can be used safely
    static_assert(std::is_trivially_copyable_v<Vertex>); //no idea

    screenVBO.setBufferData(std::as_bytes(std::span(screenVertices)));
    screenVAO.attachVertexBuffer(0, screenVBO.getID(), sizeof(ScreenVertex));
    screenVAO.addAttrib(0, 0, 2, GL_FLOAT, offsetof(ScreenVertex, x));
    screenVAO.addAttrib(1, 0, 2, GL_FLOAT, offsetof(ScreenVertex, u));



    vbo.setBufferData(std::as_bytes(std::span(vertices)));
    ebo.setBufferData(std::as_bytes(std::span(indices)));


    vao.attachVertexBuffer(0, vbo.getID(), sizeof(Vertex));
    vao.attachElementBuffer(ebo.getID());
    vao.addAttrib(0, 0, 3, GL_FLOAT, offsetof(Vertex, x));
    vao.addAttrib(1,0,3, GL_FLOAT, offsetof(Vertex, r));
    vao.addAttrib(2,0,2, GL_FLOAT, offsetof(Vertex, u));


    fbo.generateTexture();
};
Renderer::~Renderer()
{
    vertices.clear();
    indices.clear();
}




void Renderer::allocateMem( size_t sizeV, size_t sizeI)
{
    vertices.reserve(sizeV + indices.size());
    indices.reserve(sizeI + indices.size());
}

void Renderer::DrawElements() const
{
    vao.Bind();
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);
}



