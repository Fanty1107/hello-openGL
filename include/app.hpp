#pragma once
#include <glad/glad.h>

#include <vector>

#include "global.hpp"
#include "objects.hpp"
#include "window.hpp"

namespace appgl {
    class App {
    	private:
			std::vector<objGL::Triangle>triangles;
			void destroy_app();
    	public:
        	fygl::Window *main_window;
			globGL::STATUS_GL init();
        	void render();
        	void win_clear(objGL::RGB& color);
        	App(fygl::Window *win);
			~App();
    };
} // namespace appgl
