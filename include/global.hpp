#pragma once
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <filesystem>
#include <memory>

namespace globGL {
    void error_callback(int error, const char *description);
    void key_callback(GLFWwindow *win, int key, int scancode, int action,
                            int mods);
    void framebuffer_size_callback(GLFWwindow *win, int width, int height);
    void callbacks(GLFWwindow *win);
	std::unique_ptr<char[]> read_file(std::filesystem::path const&, std::size_t* out_size = nullptr);
    bool sucess_comp(const unsigned int& shader);

	enum class STATUS_GL{
        ERROR_GLAD_INIT,
        ERROR_COMP_SHADERS,
        ERROR_READ_FILE,
        ERROR_LINK_SHADERS,
        SUCESS,
        UNKOWN,
    };
    std::string_view status_to_string(STATUS_GL);
    void log_status(const std::string_view& message,STATUS_GL);

}
