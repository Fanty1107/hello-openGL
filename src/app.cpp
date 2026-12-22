#include <iostream>

#include "app.hpp"

#include "global.hpp"
#include "objects.hpp"

static constexpr int num_triangles = 2;

namespace appgl {
	using namespace globGL;
    App::App(fygl::Window *win) : main_window(win) {}
    STATUS_GL App::init(){
    	triangles.reserve(num_triangles);
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to init GLAD\n";
            return STATUS_GL::ERROR_GLAD_INIT;
        }
        
		std::vector<float> vertices = {
    		-0.9f, -0.4f, 0.0f,
    		-0.1f, -0.4f, 0.0f,
    		-0.5f,  0.4f, 0.0f
        };
		std::vector<float> vertices_second = {
     	 	 0.1f, -0.4f, 0.0f,
     	 	 0.9f, -0.4f, 0.0f,
     	 	 0.5f,  0.4f, 0.0f
        };
		objGL::Triangle triangle(vertices);
		objGL::Triangle triangle_two{vertices_second};

		STATUS_GL result_two = objGL::init_t(triangle_two, 
				"../shaders/vertex.glsl", "../shaders/fragment_2.glsl");
        STATUS_GL result = objGL::init_t(triangle, 
        		"../shaders/vertex.glsl", "../shaders/fragment.glsl");
        log_status("Triangle init", result);
        log_status("Triangle init 2:", result_two);
        if (result != STATUS_GL::SUCESS && result_two != STATUS_GL::SUCESS) {
       		return result; 
        }
		triangles.emplace_back(std::move(triangle));
        triangles.emplace_back(std::move(triangle_two));
        glViewport(0, 0, main_window->width, main_window->height);
        return STATUS_GL::SUCESS;
    }
    void App::win_clear(objGL::RGB& color){
        glClearColor(color.r, color.g, color.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
	App::~App(){
		destroy_app();
		triangles.clear();
		std::cout << "[OK]: App exit successfully" << std::endl;
	}
    void App::destroy_app(){
    	for (auto& obj : triangles) {
    		glDeleteVertexArrays(1, &obj.VAO);
    		glDeleteBuffers(1, &obj.VBO);
    		glDeleteProgram(obj.shaderProgram);
    	}
    }
    void App::render() {
        int n = 200;
        int i = 0;
		objGL::RGB color1(1.0f, 0.0f, 0.6f);
		objGL::RGB color2(0.0f, 0.3f, 0.0f);
		objGL::RGB cur_color;
        while (!main_window->should_close()) {
            //render
            if(i != n*2){//stop at 1
                cur_color = objGL::color_to_color(++i, n, color1, color2);
            }
            win_clear(cur_color);
            glUseProgram(triangles.at(0).shaderProgram);
            glBindVertexArray(triangles.at(0).VAO);
            glDrawArrays(GL_TRIANGLES,0,3);

            glUseProgram(triangles.at(1).shaderProgram);
            glBindVertexArray(triangles.at(1).VAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            //check calls and swap buffer
            glfwPollEvents();
            glfwSwapBuffers(main_window->w_ptr);
        }
    }
} // namespace appgl
