#include "graphics/rendering/shader/shader.h"
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "graphics/window/Window.h"
#include "graphics/rendering/shader/generated_shaders.h"
#include "graphics/rendering/renderer/Renderer.h"
#include "graphics/ImageLoader/ImageTexture.h"
#include "graphics/ImageLoader/ImageLoader.h"
#include <optional>


int main(){
    float deltaTime = 0;
    float lastTime = 0;
    std::optional<Window> window;
    std::optional<Shader> shader;
    std::optional <Shader> screenShader;
    std::optional <Renderer> renderer;
    //@todo move image loader into optional
    ImageTexture imageTexture;
    try{
        window.emplace(800,800, [&renderer](int w, int h) {
            if( renderer) { renderer->fbo.resize(w,h); }
        });
        shader.emplace(generated_shaders::default_vert, generated_shaders::default_frag);
        screenShader.emplace(generated_shaders::screen_vert, generated_shaders::screen_frag);
        renderer.emplace();
        window->notifyResize(); // resize the window so it calls the  frame buffer resize callback and  resizes the FBO texture into correct size
        imageTexture = ImageLoader::loadImage(ASSETS_DIR "/textures/container.jpg");
        //@todo compile the image into bytes and store it in code

    }catch (const std::runtime_error& error) {
        std::cerr << error.what() << std::endl;
        return -1;
    }


    screenShader->use();
    GLint loc = glGetUniformLocation(screenShader->ID, "screenTexture");
    if (loc != -1) {
        glUniform1i(loc, 0);
    }


    //LOOP=====================================LOOP//
    while(!glfwWindowShouldClose(window->window))
    {
        //time logic
        //==============//
        const auto currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastTime;
        lastTime = currentFrame;
        //proces input
        //============//
        window->processInput(&shader.value());



        //@todo make this whole function commented and split it into smaller more understandable functions
        renderer->fbo.Bind();
            //glEnable(GL_DEPTH_TEST); // future proofing for 3D

            glClearColor(0.2f, 0.2333f, 0.3f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            shader->use();
            glBindTexture(GL_TEXTURE_2D, imageTexture.ID);
            renderer->DrawElements();
        renderer->fbo.Unbind();
        //glDisable(GL_DEPTH_TEST); // future proofing for 3D


        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        screenShader->use();
        renderer->screenVAO.Bind();
        glBindTexture(GL_TEXTURE_2D, renderer->fbo.getTextureID());
        glDrawArrays(GL_TRIANGLES, 0,6);



        //glfw - swap buffers and poll inpout + output events (keypress, mouse move ...);
        //================================================================================//
        glfwSwapBuffers(window->window);
        glfwPollEvents();
    }


    //END
    return 0;
}