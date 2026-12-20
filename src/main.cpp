#include <iostream>

#include "app.hpp"
#include "global.hpp"
#include "window.hpp"

int main(void) {
    fygl::Window window(800, 600, "Hello gl");
    window.init_window();
    setGL::callbacks(window.w_ptr);
    appgl::App app(&window);
	setGL::STATUS_GL app_status = app.init();
	std::cout << "App init: "<<setGL::status_to_string(app_status) << std::endl;
    if(app_status != setGL::STATUS_GL::SUCESS){
       return -1;
    }
    app.render();
    return 0;
}
