#pragma once
#include <glad/glad.h>
#include "window.hpp"

namespace appgl {
    enum STATUS_GL{
        ERROR_GLAD_INIT,
        SUCESS,
        UNKOWN,
    };
    struct RGB{
        float r;
        float g;
        float b;
        RGB(float r, float g, float b);
        RGB intersection(int increment, int time_control, RGB rgb1, RGB rgb2);
    };
    struct App {
        fygl::Window *main_window;
        STATUS_GL init();
        void render();
        void win_clear(RGB& color);
        App(fygl::Window *win);
    };
} // namespace appgl
