## OpenGl Template

a small OpenGL 4.6 starter with Direct State Access (DSA) 

> [!IMPORTANT]
> This repo contains no  AI-generated code, and it never will. AI tools may only be used for code review and learning.
> #### Exception:
> * [generated_shaders.h](src/graphics/rendering/shader/generated_shaders.h)
> * Hard Debugging

## included

- **window** ([Window.h](src/graphics/window/Window.h)): GLFW window with OpenGL 4.6 
- **GL object class** (RAII, non-copyable, DSA): `bufferObject`, `VAO`, `FBO` and `textureObject` in [src/graphics/objects](src/graphics/objects).
- **framebuffer :** the screen is drawn into `FBO` then rendered on a fullscreen quad. FBO resizes automaticly thanks to window callback
- **shader** ([shader.h](src/graphics/rendering/shader/shader.h))
- **embedded shaders:** [shaders/](shaders)  turned into a C++ header 
- **GL debug output:** OpenGL warnings 



## Requirements
- CMake **4.2** 
- C++23 
- GLFW **3.3** 
- **OpenGL 4.6**




## Starting 

1. Clone 
2. Change the name in `project(...)` in [CMakeLists.txt](CMakeLists.txt)
3. Change the window title [Window.cpp](src/graphics/window/Window.cpp)



## Known issues 

- **two-phase init left in `VAO`:** [`VAO::init()`](src/graphics/objects/vertexArray/VAO.h) has to be called after construction. but fuck vao nobody likes vao. Yes i will fix it "eventually"
- **`ImageLoader` doesnt use DSA :** [ImageLoader.cpp](src/graphics/ImageLoader/ImageLoader.cpp) uses `glGenTextures` and `glBindTexture` never deletes the texture it creates (it also leaks it if loading fails :] )  and always uploads as `GL_RGB` for some reason.!!
- **an exception in GLFW callback:** `FBO::resize` throws `std::runtime_error` when the framebuffer is incomplete. GLFW is a C library and cannot do C++ exceptions.
- **generated header lives in `src/`:** `generated_shaders.h` is written into the source tree by CMake 
