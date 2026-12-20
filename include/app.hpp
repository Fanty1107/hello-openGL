#pragma once
#include <glad/glad.h>

#include "window.hpp"

namespace appgl {
    enum STATUS_GL{
        ERROR_GLAD_INIT,
        ERROR_COMP_SHADERS,
        ERROR_READ_FILE,
        ERROR_LINK_SHADERS,
        SUCESS,
        UNKOWN,
    };
    struct RGB{
        float r;
        float g;
        float b;
        RGB();
        RGB(float r, float g, float b);
        RGB color_to_color(int increment, int time_control, RGB rgb1, RGB rgb2);
    };
    class App {
    	private:
    		STATUS_GL init_triangle();
    		bool sucess_comp(const unsigned int& shader);
    	public:
        	fygl::Window *main_window;
        	STATUS_GL init();
        	void render();
        	void win_clear(RGB& color);
        	App(fygl::Window *win);
    };
} // namespace appgl
