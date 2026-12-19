#include <iostream>

#include "app.hpp"


namespace appgl {
	const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";
    App::App(fygl::Window *win) : main_window(win) {}

    STATUS_GL App::init_triangle(){
    	//declaring the coord of vertices
    	constexpr float vertices[] = {
    		-0.5f, -0.5f, 0.0f,
     	 	 0.5f, -0.5f, 0.0f,
     	 	 0.0f,  0.5f, 0.0f
    	};
    	unsigned int VBO{};
    	//gen vertex buffer objs
    	glGenBuffers(1, &VBO);
    	//Binding the VBO to GL_ARRAY_BUFFER, 
    	//all GL_ARRAY_BUFFER calls refers to VBO at this point
    	glBindBuffer(GL_ARRAY_BUFFER, VBO);
    	/*Copy the data in vertices to GL_ARRAY_BUFFER
    	 4 arg specify how we want the gpu to manage that data,
		 GL_STATIC_DRAW = data set once and used many times
		 GL_STREAM_DRAW = data set once and used at most few times
		 GL_DYNAMIC_DRAW = data is changed a lot and used many times
		*/
    	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    	//create a shader object, passing the type of shader we need, GLuint is unsigned int
    	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    	//Attach the shader source to vetexShader object, 
    	//1 here specify how many strings we are passing as source code, the string passed is a addrs of a pointer 
    	//the last arg specify an array of strings length
    	glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    	//OpenGL needs to compile the shaders in runtime
    	glCompileShader(vertexShader);
    	//Check if the compilation was successful
    	int sucess{};
		char infoLog[512];
		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &sucess);
		if (!sucess) {
			glad_glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
			std::cerr << "Error in compiling shaders: " << infoLog << std::endl; 
			return ERROR_COMP_SHADERS;
		}
		//TODO: continue in fragment shader

		return SUCESS;	
    }
    STATUS_GL App::init(){
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to init GLAD\n";
            return STATUS_GL::ERROR_GLAD_INIT;
        }
        init_triangle();
        glViewport(0, 0, main_window->width, main_window->height);
        return STATUS_GL::SUCESS;
    }
    RGB::RGB(){}
    RGB::RGB(float red, float green, float blue) : r(red), g(green), b(blue){}
    RGB color_to_color(int increment, int time_control, RGB rgb1, RGB rgb2){
        float t = static_cast<float>(increment)/time_control * 0.5;//t = 0..1 always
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
        int n = 200;
        int i = 0;
        RGB color1(1.0f, 0.0f, 0.0f);
        RGB color2(0.0f, 0.0f, 1.0f);
        RGB cur_color;
        while (!main_window->should_close()) {
            //render
            if(i != n*2){//stop at 1
                cur_color = color_to_color(++i, n, color1, color2);
            }
            win_clear(cur_color);

            //check calls and swap buffer
            glfwPollEvents();
            glfwSwapBuffers(main_window->w_ptr);
        }
    }
} // namespace appgl
