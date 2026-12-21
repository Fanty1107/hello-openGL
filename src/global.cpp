#include <fstream>
#include <iostream>

#include "global.hpp"


namespace globGL {
    void key_callback(GLFWwindow *win, int key, int scancode, int action,
                            int mods) {
        (void)mods;
        (void)scancode;
    //    std::cout << "Key: " << key << " pressed\n";
    //    std::cout << "Scancode: " << scancode << std::endl;
    //    std::cout << "Mods: " << mods << std::endl;
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        	glfwSetWindowShouldClose(win, true);
        }
    }
    void error_callback(int error, const char *description){
        std::cerr << "[Error: " << error << "] ->" << description << '\n';
    }
    void framebuffer_size_callback(GLFWwindow *win, int width, int height){
        (void)win;
        glViewport(0, 0, width, height);
    }
    void callbacks(GLFWwindow *window){
        glfwSetErrorCallback(error_callback);
        glfwSetKeyCallback(window, key_callback);
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    }
    namespace fs = std::filesystem;
    std::unique_ptr<char[]> read_file(fs::path const& p, std::size_t* out_size) {
    std::error_code ec;
    auto size = fs::file_size(p, ec);
    if (ec || size == 0) {
        std::cerr << "Error getting file size for " << p << ": " << ec.message() << '\n';
        return nullptr;
    }

    std::ifstream file(p, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening " << p << '\n';
        return nullptr;
    }

    auto buf = std::make_unique<char[]>(size + 1);
    if (!file.read(buf.get(), static_cast<std::streamsize>(size))) {
        std::cerr << "Error reading " << p
                  << " (gcount=" << file.gcount()
                  << ", fail=" << file.fail()
                  << ", bad=" << file.bad() << ")\n";
        return nullptr;
    }

    buf[size] = '\0';
    if (out_size) {
        *out_size = size;
    }
    return buf;
}
    std::string_view status_to_string(STATUS_GL s){
    		switch (s) {
    			case STATUS_GL::ERROR_GLAD_INIT:
    					return "Error glad init";
    			case STATUS_GL::ERROR_COMP_SHADERS:
    					return "Error compiling shaders";
    			case STATUS_GL::ERROR_LINK_SHADERS:
    					return "Error linking shaders";
    			case STATUS_GL::ERROR_READ_FILE:
    					return "Error reading file";
    			case STATUS_GL::SUCESS:
    					return "OK: SUCESS";
    			case STATUS_GL::UNKOWN:
    					return "UNKOWN case";
    		}
    		return "ERROR MASTER SUPREME";
    	}
	void log_status(const std::string_view& message, STATUS_GL s){
    	switch (s) {
    		case STATUS_GL::ERROR_GLAD_INIT:
				std::cerr << message << " Error glad init" << std::endl;
				break;
    		case STATUS_GL::ERROR_COMP_SHADERS:
				std::cerr << message << " Error compiling shaders" << std::endl;
				break;
    		case STATUS_GL::ERROR_LINK_SHADERS:
				std::cerr << message << " Error linking shaders" << std::endl;
				break;
    		case STATUS_GL::ERROR_READ_FILE:
				std::cerr << message << " Error reading file" << std::endl;
				break;
    		case STATUS_GL::SUCESS:
				std::cout << message << " OK: SUCESS" << std::endl;
				break;
    		case STATUS_GL::UNKOWN:
				std::cerr << message << " UNKOWN case" << std::endl;
				break;
    	}
	}
    bool sucess_comp(const unsigned int &shader){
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
}
