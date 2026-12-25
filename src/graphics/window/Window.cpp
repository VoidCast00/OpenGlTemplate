#include "graphics/window/Window.h"
#include <iostream>



static void APIENTRY debugCallback(GLenum, GLenum, GLuint id, GLenum severity,
                                   GLsizei, const GLchar* message, const void*)
{
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) {return;}
    const char* level = { };
    if (severity == GL_DEBUG_SEVERITY_HIGH){level = "High!!";}
    else if (severity == GL_DEBUG_SEVERITY_MEDIUM){level = "Medium";}
    else if (severity == GL_DEBUG_SEVERITY_LOW){level = "Low";}
    std::cerr << "[GL " << level << "] (" << id << ") " << message << '\n';
}


Window::Window(GLsizei w, GLsizei h, std::function<void(int,int)> resizeFunction) :
    resizeFBO_texture(std::move(resizeFunction)),  //std::move prevents from storing the variable "resizeFunction" takes it over and resets it
    HEIGHT(h),
    WIDTH(w)
{
    glfwSetErrorCallback(glfwErrorCallback); // set a error callback for handling errors
    if (!glfwInit()) //chek for correct initialization
    {
        throw std::runtime_error("failed to init glfw");

    }
    // set the version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //debug on
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);

    // create a window pointer
    window = glfwCreateWindow(WIDTH, HEIGHT, "OpenGlTemplate", nullptr, nullptr);
    if (window == nullptr) // chek for correct window creation
    {
        throw std::runtime_error("failed to create a window");
    }

    glfwMakeContextCurrent(window); // apply the window
    glfwSetWindowUserPointer(window, this); // pass "this" - *Window* inside the "framebuffer_size_callback" function
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); // set a function for resizing the window

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        throw std::runtime_error("failed to load glad");
    }
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(debugCallback, nullptr);
    glViewport(0, 0, WIDTH, HEIGHT);

}

Window::~Window(){
    if (window){
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
}


void Window::glfwErrorCallback(const int error, const char* description) {
    std::printf("Error %d: %s\n", error, description); 
}

void Window::framebuffer_size_callback( GLFWwindow *window,  int width,  int height)
{
    glViewport(0, 0, width, height);

    //  function "framebuffer_size_callback" is a static bc its and callback that is not directly called by the Window class but by GLFW itself plus it is a C library that only accepts plain function pointers
    // that means i need to pass in  *this* as an input somehow

    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window)); // when using static cast avoid using the same type and use auto
    if (self &&  self->resizeFBO_texture) {
        self->resizeFBO_texture(width, height);

    }


}
void Window::notifyResize() const {
    int w,h;
    glfwGetWindowSize(window, &w, &h);
    framebuffer_size_callback(window, w, h);
}



void Window::processInput(const Shader* shader)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
    //template
    // if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    // {
    //     cameraPosX += 0.04f;
    //     shader->setData("x", cameraPosX);
    //     //std::cout << cameraPosX<< "\n";
    // }
}

