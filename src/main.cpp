#include "app.hpp"
#include "global.hpp"
#include "window.hpp"

int main(void) {
    fygl::Window window(800, 600, "Hello gl");
    window.init_window();
    globGL::callbacks(window.w_ptr);
    appgl::App app(&window);
	globGL::STATUS_GL app_status = app.init();
	globGL::log_status("App init: ", app_status);
    if(app_status != globGL::STATUS_GL::SUCESS){
       return -1;
    }
    app.render();
    return 0;
}
