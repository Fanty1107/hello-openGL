#include "window.hpp"
#include "app.hpp"

int main(){
    fygl::Window window(800,600,"Hello gl");
    window.initWindow();
    appgl::App app(&window);
    app.run();
    return 0;
}
