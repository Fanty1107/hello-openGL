#include "global.hpp"
#include <iostream>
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
    void callbacks(GLFWwindow *window){
        glfwSetKeyCallback(window, key_callback);
        glfwSetErrorCallback(error_callback);
    }
}
