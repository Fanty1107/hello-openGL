#include "app.hpp"

namespace appgl {
    App::App(fygl::Window *win) : main_window(win) {}
    void App::run() {
        while (!main_window->shouldClose()) {
            glClear(GL_COLOR_BUFFER_BIT);
            glfwSwapBuffers(main_window->w_ptr);
            glfwPollEvents();
        }
    }
} // namespace appgl
