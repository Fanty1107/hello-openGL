#pragma once
#include "window.hpp"

namespace appgl {
    struct App{
        fygl::Window *main_window;
        static void key_callback(GLFWwindow *win, int key, int scancode,int action, int mods);
        void run();
        App(fygl::Window *win);
    };
}
