#include "app.hpp"
#include <iostream>

namespace appgl {
    App::App(fygl::Window *win) : main_window(win) {}
    STATUS_GL App::init(){
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to init GLAD\n";
            return STATUS_GL::ERROR_GLAD_INIT;
        }
        glViewport(0, 0, main_window->width, main_window->height);
        return STATUS_GL::SUCESS;
    }
    RGB::RGB(float red, float green, float blue) : r(red), g(green), b(blue){}
    RGB intersection(int increment, int time_control, RGB rgb1, RGB rgb2){
        float t = static_cast<float>(increment)/time_control * 0.5;
        float r = (1 - t)*rgb1.r + t*rgb2.r;
        float g = (1 - t)*rgb1.g + t*rgb2.g;
        float b = (1 - t)*rgb1.b + t*rgb2.b;
        return RGB(r,g,b);
    }
    void App::win_clear(RGB& color){
        glClearColor(color.r, color.g, color.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
    void App::render() {
        int n = 100;
        int i = 0;
        RGB color1(1.0f, 0.0f, 0.0f);
        RGB color2(0.0f, 1.0f, 0.0f);
        while (!main_window->shouldClose()) {
            //render
            RGB cur_color = intersection(++i, n, color1, color2);
            win_clear(cur_color);

            //check calls and swap buffer
            glfwPollEvents();
            glfwSwapBuffers(main_window->w_ptr);
        }
    }
} // namespace appgl
