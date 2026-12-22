#include <iostream>

#include "objects.hpp"


namespace objGL {
	Triangle::Triangle(){
		VBO = 0;
		VAO = 0;
		shaderProgram = 0;
	}

	using namespace globGL;
    globGL::STATUS_GL init_t(Triangle& t, 
    		std::filesystem::path const& vertex_path, std::filesystem::path const& fragment_path){
    	size_t size_vertex = 0;
    	size_t size_frag = 0;
		std::unique_ptr<char[]> vertexShaderSource = read_file(vertex_path, &size_vertex);
		std::unique_ptr<char[]> fragmentShaderSource = read_file(fragment_path, &size_frag);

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
    	glBufferData(
    			GL_ARRAY_BUFFER,
    			static_cast<GLsizeiptr>(t.vertices.size() * sizeof(float)),
    			t.vertices.data(),
    			GL_STATIC_DRAW
    			);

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
    RGB::RGB(){}
    RGB::RGB(float red, float green, float blue) : r(red), g(green), b(blue){}
    RGB color_to_color(int increment, int time_control, RGB rgb1, RGB rgb2){
        float t = static_cast<float>(increment)/time_control * 0.5;//t = 0..1 always
        float r = (1 - t)*rgb1.r + t*rgb2.r;
        float g = (1 - t)*rgb1.g + t*rgb2.g;
        float b = (1 - t)*rgb1.b + t*rgb2.b;
        return RGB(r,g,b);
    }
}//namespace objGL 
