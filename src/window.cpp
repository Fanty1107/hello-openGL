#include <iostream>

#include "window.hpp"


namespace fygl {
    Window::Window(GLFWwindow *win, const int w, const int h, const std::string wN) :
    w_ptr(win), width(w), height(h), windowName(wN){}

    Window::Window(const int w, const int h, const std::string wN)
        : width(w), height(h), windowName(wN) {}
    Window::~Window() {
        glfwDestroyWindow(w_ptr);
        glfwTerminate();
		std::cout << "[OK]: Window close successfully" << std::endl;
    }
    void Window::init_window() {
        if (!glfwInit()) {
            std::cerr << "Error: Init glfw\n";
            return;
        }
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        w_ptr = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);

        if (!w_ptr) {
            std::cerr << "Error: Creating window\n";
            return;
        }
        glfwMakeContextCurrent(w_ptr);
    }
} // namespace fygl
