#include <iostream>

#include "app.hpp"

#include "global.hpp"

namespace appgl {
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
		//use that and delete shaders already linked
		glUseProgram(shaderProgram);
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		/*specify how the openGL should interpret the data i passed in
		 the first arg is the position vertex attribute i specify that in ../shaders/vertex.glsl
		 the second is the size of the vertex, in this case is vec3
		 the third specify which data type should use, vec is all floats	
		 the rest check a doc
		  */
		glVertexAttribPointer(0 , 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void*>(0));
		glEnableVertexAttribArray(0);
		//TODO: continue with vertex array object(VAO)

		return SUCESS;	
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
        if (!(result == SUCESS)) {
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

            //check calls and swap buffer
            glfwPollEvents();
            glfwSwapBuffers(main_window->w_ptr);
        }
    }
} // namespace appgl
