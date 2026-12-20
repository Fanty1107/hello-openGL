#include <iostream>

#include "app.hpp"

#include "global.hpp"

namespace appgl {
//TODO: Refactor this all of this triangle init in other file
	Triangle::Triangle(){}
	Triangle t{};
    App::App(fygl::Window *win) : main_window(win) {}

    STATUS_GL App::init_triangle(){
    	//declaring the coord of vertices
    	constexpr float vertices[] = {
    		-0.5f, -0.5f, 0.0f,
     	 	 0.5f, -0.5f, 0.0f,
     	 	 0.0f,  0.5f, 0.0f
    	};
    	size_t size_vertex = 0;
    	size_t size_frag = 0;
		std::unique_ptr<char[]> vertexShaderSource = setGL::read_file("../shaders/vertex.glsl", &size_vertex);
		std::unique_ptr<char[]> fragmentShaderSource = setGL::read_file("../shaders/fragment.glsl", &size_frag);
		if (!vertexShaderSource || !fragmentShaderSource) {
			return STATUS_GL::ERROR_READ_FILE;	
		}
		const GLchar* vertex_cptr = vertexShaderSource.get();
		const GLint len_vertex = static_cast<GLint>(size_vertex);
		const GLchar* fragment_cptr = fragmentShaderSource.get();
		const GLint len_frag = static_cast<GLint>(size_frag);

    	//create a shader object, passing the type of shader we need, GLuint is unsigned int
    	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    	//Attach the shader source to vertexShader object, 
    	//1 here specify how many strings we are passing as source code, the string passed is a addrs of a pointer 
    	//the last arg specify an array of strings length
    	glShaderSource(vertexShader, 1, &vertex_cptr, &len_vertex);
    	//OpenGL needs to compile the shaders in runtime
    	glCompileShader(vertexShader);
    	//Check if the compilation was successful
    	if (!sucess_comp(vertexShader)) {
    		return STATUS_GL::ERROR_COMP_SHADERS;	
    	}
		unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShader, 1, &fragment_cptr, &len_frag);
		glCompileShader(fragmentShader);
		if (!sucess_comp(fragmentShader)) {
			return STATUS_GL::ERROR_COMP_SHADERS;
		}
		//linking and creating a shader program
		unsigned int shaderProgram = glCreateProgram();
		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);
		glLinkProgram(shaderProgram);
		int sucess{};
		char info_log[512];
		glGetProgramiv(shaderProgram, GL_LINK_STATUS, &sucess);
		if (!sucess) {
			glGetProgramInfoLog(shaderProgram, 512, nullptr, info_log);
			std::cerr << "Error in linking shders: " << info_log << std::endl;
			return STATUS_GL::ERROR_LINK_SHADERS;
		}
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		unsigned int VAO{}, VBO{};
		glGenVertexArrays(1, &VAO);
    	glGenBuffers(1, &VBO);
    	// bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    	glBindVertexArray(VAO);

    	glBindBuffer(GL_ARRAY_BUFFER, VBO);
    	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    	glEnableVertexAttribArray(0);

    	// note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
    	glBindBuffer(GL_ARRAY_BUFFER, 0); 

    	// You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    	// VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    	glBindVertexArray(0);
    	t.VAO = VAO;
    	t.VBO = VBO;
    	t.shaderProgram = shaderProgram;

		return STATUS_GL::SUCESS;	
    }
    bool App::sucess_comp(const unsigned int &shader){
    	int sucess{};
    	char info_log[512];
    	glGetShaderiv(shader, GL_COMPILE_STATUS, &sucess);
    	if (!sucess) {
    		glGetShaderInfoLog(shader, 512, nullptr, info_log);
			std::cerr << "Error in compiling shaders: " << info_log << std::endl; 
			return false;
    	}
    	return true;
    }
    STATUS_GL App::init(){
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to init GLAD\n";
            return STATUS_GL::ERROR_GLAD_INIT;
        }
        STATUS_GL result = init_triangle();
		std::cout << "Triangle init: " << status_to_string(result) << std::endl;
        if (!(result == STATUS_GL::SUCESS)) {
       		return result; 
        }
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
            glUseProgram(t.shaderProgram);
            glBindVertexArray(t.VAO);
            glDrawArrays(GL_TRIANGLES,0,3);

            //check calls and swap buffer
            glfwPollEvents();
            glfwSwapBuffers(main_window->w_ptr);
        }
    }

    constexpr std::string_view status_to_string(STATUS_GL s){
    		switch (s) {
    			case appgl::STATUS_GL::ERROR_GLAD_INIT:
    					return "Error glad init";
    			case appgl::STATUS_GL::ERROR_COMP_SHADERS:
    					return "Error compiling shaders";
    			case appgl::STATUS_GL::ERROR_LINK_SHADERS:
    					return "Error linking shaders";
    			case appgl::STATUS_GL::ERROR_READ_FILE:
    					return "Error reading file";
    			case appgl::STATUS_GL::SUCESS:
    					return "OK: SUCESS";
    			case appgl::STATUS_GL::UNKOWN:
    					return "UNKOWN case";
    		}
    		return "ERROR MASTER SUPREME";
    	}
} // namespace appgl
