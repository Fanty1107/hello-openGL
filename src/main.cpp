#include "global.hpp"
#include "app.hpp"
#include "window.hpp"

int main(void) {
    fygl::Window window(800, 600, "Hello gl");
    window.initWindow();
    setGL::callbacks(window.w_ptr);
    appgl::App app(&window);
    if(app.init() == appgl::STATUS_GL::ERROR_GLAD_INIT){
       return -1;
    }
    app.render();
    return 0;
}
