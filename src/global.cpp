#include <iostream>

#include "global.hpp"


namespace setGL {
    void key_callback(GLFWwindow *win, int key, int scancode, int action,
                            int mods) {
        std::cout << "Key: " << key << " pressed\n";
        std::cout << "Scancode: " << scancode << std::endl;
        std::cout << "Mods: " << mods << std::endl;
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        	glfwSetWindowShouldClose(win, true);
        }
    }
    void error_callback(int error, const char *description){
        std::cerr << "[Error: " << error << "] ->" << description << '\n';
    }
    void framebuffer_size_callback(GLFWwindow *win, int width, int height){
        (void)win;
        glViewport(0, 0, width, height);
    }
    void callbacks(GLFWwindow *window){
        glfwSetErrorCallback(error_callback);
        glfwSetKeyCallback(window, key_callback);
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    }
}
