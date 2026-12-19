#pragma once
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#include <string>

namespace fygl {
    struct Window {
        GLFWwindow *w_ptr;
        const int width;
        const int height;
        const std::string windowName;
        bool should_close() { return glfwWindowShouldClose(w_ptr); }
        void init_window();
        Window(const int w, const int h, const std::string wN);
        Window(GLFWwindow *win, const int w, const int h, const std::string wN);
        ~Window();
    };
} // namespace fygl
