#pragma once
#include <glad/glad.h>

#include "global.hpp"
#include "window.hpp"

namespace appgl {
    struct Triangle {
    	unsigned int VAO;	
    	unsigned int VBO;
    	unsigned int shaderProgram;
    	Triangle();
    	Triangle(unsigned int VA, unsigned int VB, unsigned int sP) : 
    		VAO(VA), VBO(VB), shaderProgram(sP){}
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
			setGL::STATUS_GL init_triangle();
    		bool sucess_comp(const unsigned int& shader);
    	public:
        	fygl::Window *main_window;
			setGL::STATUS_GL init();
        	void render();
        	void win_clear(RGB& color);
        	App(fygl::Window *win);
    };
} // namespace appgl
