#pragma once
#include <vector>

#include "global.hpp"

namespace objGL{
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
    };
        RGB color_to_color(int increment, int time_control, RGB rgb1, RGB rgb2);

    globGL::STATUS_GL init_t(std::vector<float> vertices,Triangle& t);
}
