#include <fstream>
#include <iostream>

#include "global.hpp"


namespace setGL {
    void key_callback(GLFWwindow *win, int key, int scancode, int action,
                            int mods) {
        std::cout << "Key: " << key << " pressed\n";
        std::cout << "Scancode: " << scancode << std::endl;
        std::cout << "Mods: " << mods << std::endl;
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
	std::unique_ptr<char[]> read_file(fs::path const& p, std::size_t* out_size){
		std::ifstream file(p);
		if (!file.is_open()) {
			std::cerr << "Error reading file " << p << std::endl;
			return nullptr;
		}
		std::size_t size = static_cast<std::size_t>(file.tellg());
		if (size == 0) {
			std::cerr << "Error determinate file size" << std::endl; 
			return nullptr;	
		}
		std::unique_ptr<char[]> buf = std::make_unique<char[]>(size + 1); // + 1 because of null char \0
		file.seekg(0);
		if (file.read(buf.get(), static_cast<std::streamsize>(size))) {
			std::cerr << "Error reading file into buffer" << std::endl;
			return nullptr;
		}
		buf[size] = '\0';
		if (out_size) {
			*out_size = size;
		}
		return buf;
	}
}
