#include <glad/glad.h>
#include "global.hpp"
#include "app.hpp"
#include "window.hpp"

int main(void) {
    fygl::Window window(800, 600, "Hello gl");
    window.initWindow();
    setGL::callbacks(window.w_ptr);
    appgl::App app(&window);
    app.run();
    return 0;
}
