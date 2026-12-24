#ifndef OPENGLTEMPLATE_WINDOW_H
#define OPENGLTEMPLATE_WINDOW_H

#include  "graphics/rendering/shader/shader.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include "graphics/rendering/renderer/Renderer.h"
#include <stdexcept>
#include <iostream>
#include <functional>


class Window:non_copyable
{
public:
     Window(int w, int h, std::function<void(int,int)> resizeFunction);
     ~Window();
     std::function<void(int,int)> resizeFBO_texture{};
     GLFWwindow* window{};
     void processInput(const Shader* shader);
     void notifyResize() const;

     GLsizei HEIGHT{};
     GLsizei WIDTH{};
     double cameraPosX{};
     double cameraPosY{};
private:
     void static framebuffer_size_callback (GLFWwindow *window, int   width, int  height); // needs to  be static bc glfw will complain
     void static glfwErrorCallback(int error, const char* description);

};





#endif