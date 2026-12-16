#pragma once
#include <GLFW/glfw3.h>

namespace setGL {
    void error_callback(int error, const char *description);
    void key_callback(GLFWwindow *win, int key, int scancode, int action,
                            int mods);
    void callbacks(GLFWwindow *win);
}
