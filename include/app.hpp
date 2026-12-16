#pragma once
#include "window.hpp"

namespace appgl {
    struct App {
        fygl::Window *main_window;
        void run();
        App(fygl::Window *win);
    };
} // namespace appgl
