#include "app.hpp"
#include <iostream>

namespace appgl {
    App::App(fygl::Window *win) : main_window(win){}
    void App::key_callback(GLFWwindow *win, int key, int scancode, int action, int mods){
        std::cout << "Key:" << key << "pressed\n";
        if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS){
            glfwSetWindowShouldClose(win, true);
        }
    }
    void App::run(){
        glfwSetKeyCallback(main_window->w_ptr, key_callback);
        while (!main_window->shouldClose()) {
            glClear(GL_COLOR_BUFFER_BIT);
            glfwSwapBuffers(main_window->w_ptr);
            glfwPollEvents();
        }
    }
}
