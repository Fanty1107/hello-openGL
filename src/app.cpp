#include <iostream>

#include "app.hpp"

#include "global.hpp"
#include "objects.hpp"

namespace appgl {
	using namespace globGL;
    App::App(fygl::Window *win) : main_window(win) {}
    STATUS_GL App::init(){
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to init GLAD\n";
            return STATUS_GL::ERROR_GLAD_INIT;
        }
        vertices = {
    		-0.5f, -0.5f, 0.0f,
     	 	 0.5f, -0.5f, 0.0f,
     	 	 0.0f,  0.5f, 0.0f
        };
        STATUS_GL result = objGL::init_t(vertices, triangle);
        log_status("Triangle init", result);
        if (result != STATUS_GL::SUCESS) {
       		return result; 
        }
        glViewport(0, 0, main_window->width, main_window->height);
        return STATUS_GL::SUCESS;
    }
    void App::win_clear(objGL::RGB& color){
        glClearColor(color.r, color.g, color.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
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
            glUseProgram(triangle.shaderProgram);
            glBindVertexArray(triangle.VAO);
            glDrawArrays(GL_TRIANGLES,0,3);

            //check calls and swap buffer
            glfwPollEvents();
            glfwSwapBuffers(main_window->w_ptr);
        }
    }

} // namespace appgl
