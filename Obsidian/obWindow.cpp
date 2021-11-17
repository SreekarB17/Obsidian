#include "glad/glad.h"
#include "obwindow.h"
#include "glm/gtc/matrix_transform.hpp"
#include <iostream>
#include "obGraphics.h"

namespace ob
{
    window* window::active_window = nullptr;
    void(*window::_userMouseCallback)(window*, double, double) = nullptr;

    window::window()
    {
        _hasRun = false;
        _window = nullptr;
        _size = glm::vec2(200, 200);
        _cam = camera();
        _mode = OB_WINDOW_WINDOWED;
        proj = glm::perspective(glm::radians(45.0f), _size.x / _size.y, 0.1f, 100.0f);
        view = glm::translate(mat4identity, glm::vec3(0.0f, 0.0f, -3.0f));
        _mvp = proj * view * _cam._model;
        _dt = _timeLast = 0;
    }

    window::~window()
    {
        // TODO: this
    }

    window::window(glm::vec2 size, std::string name, int mode) : _size(size), _name(name), _mode(mode), _cam()
    {
        _cam.set_pos(glm::vec3(0, 0, -3));
        proj = glm::perspective(glm::radians(45.0f), _size.x / _size.y, 0.1f, 100.0f);
        view = glm::translate(glm::mat4(1), glm::vec3(0.0f, 0.0f, -3.0f));
        _mvp = proj * view * _cam._model;
        _dt = _timeLast = 0;
        _hasRun = false;
        _window = nullptr;
    }

    int window::run()
    {
        glfwInit();
        _window = glfwCreateWindow((int)_size.x, (int)_size.y, _name.c_str(), _mode == OB_WINDOW_FULLSCREEN ? glfwGetPrimaryMonitor() : null, null);
        if (_window == nullptr)
        {
            ob_err("GLFW window creation failed.");
            glfwTerminate();
            return -1;
        }
        glfwMakeContextCurrent(_window);
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            ob_err("GLAD initialization failed.\n");
            return -1;
        }
        glViewport(0, 0, (int)_size.x, (int)_size.y);
        glClearColor(0.5f, 0.5f, 0.5f, 1);
        glfwSetFramebufferSizeCallback(_window, _size_callback);
        gp::graphics_prepare();
        _shader = shader("shaders/vertshader.glsl", "shaders/fragshader.glsl");
        _shader.use();
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);

        active_window = this;
        glEnable(GL_DEPTH_TEST);
        glfwSwapInterval(1);
        return 0;
    }

    void window::close()
    {
        glfwSetWindowShouldClose(_window, 1);
    }

    void window::update()
    {
        if (_window != nullptr)
        {

            _dt = (float)glfwGetTime() - _timeLast;
            _timeLast = (float)glfwGetTime();
            // TODO: Only calculate when there is a change in proj, model, or model
            _mvp = proj * view * _cam._model;
      
            _shader.use();
            _shader.set_mat4("uModel", _cam._model);
            // TODO: Only calculate when there is a change in model
            _shader.set_mat4("uInvModel", glm::inverse(_cam._model));
            _shader.set_mat4("uMVP", _mvp);
            _shader.set_vec3("uObjColor", glm::vec3(1.0f, 1, 1));
            _shader.set_vec3("uLightColor", glm::vec3(1.0f, 1.0f, 1.0f));
            _shader.set_vec3("uLightPos", glm::vec3(0, 1.0f, 0));
            _shader.set_vec3("uViewPos", _cam._pos);
            glDrawElements(GL_TRIANGLES, 300, GL_UNSIGNED_INT, 0);
            //glDrawArrays(GL_TRIANGLES, 0, 36);
            glfwSwapBuffers(_window);       
            glfwPollEvents();
        }
    }

    bool window::should_close()
    {
        return glfwWindowShouldClose(_window);
    }

    bool window::loop()
    {
        update();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        return !glfwWindowShouldClose(_window);
    }

    float window::delta_time()
    {
        return _dt;
    }

    bool window::is_key_down(int key)
    {
        return glfwGetKey(_window, key);
    }

    void window::set_mouse_move_callback(void(*func)(window*, double, double))
    {
        _userMouseCallback = func;
        glfwSetCursorPosCallback(_window, _mouse_callback);
    }

    camera* window::cam()
    {
        return &_cam;
    }


    void window::_size_callback(GLFWwindow* window, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    void window::_mouse_callback(GLFWwindow* win, double x, double y)
    {
        _userMouseCallback(active_window, x, y);
    }

    glm::vec2 window::get_size()
    {
        return _size;
    }

    void window::set_size(glm::vec2 a)
    {
        _size = a;
    }

    std::string window::get_name()
    {
        return _name;
    }

    shader window::get_shader()
    {
        return _shader;
    }

    void window::set_shader(shader _s)
    {
        _shader = _s;
    }

    void window::set_name(std::string a)
    {
        _name = a;
        glfwSetWindowTitle(_window, _name.c_str());
    }
}