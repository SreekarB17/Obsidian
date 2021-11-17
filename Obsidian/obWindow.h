#pragma once

#include "obCore.h"
#include "GLFW/glfw3.h"
#include "glm/glm.hpp"
#include "obCamera.h"
#include "obShader.h"


namespace ob
{
	constexpr int OB_WINDOW_WINDOWED = 0;
	constexpr int OB_WINDOW_FULLSCREEN = 1;

	class window
	{
	public:
		static window* active_window;
		window();
		~window();
		window(glm::vec2 size, std::string name, int mode);
		int run();
		void close();
		glm::vec2 get_size();
		void set_size(glm::vec2);
		std::string get_name();
		shader get_shader();
		void set_shader(shader _s);
		void set_name(std::string);
		void update();
		bool should_close();
		bool loop();
		float delta_time();
		bool is_key_down(int key);
		void set_mouse_move_callback(void(*func)(window*, double, double));
		camera* cam();
		glm::mat4 view;
		glm::mat4 proj;
	private:
		friend class camera;
		bool _hasRun;
		glm::vec2 _size;
		std::string _name;
		GLFWwindow* _window;
		shader _shader;
		int _mode;
		glm::mat4 _mvp;
		float _timeLast;
		float _dt;
		camera _cam;
		static void(*_userMouseCallback)(window*, double, double);
		static void _size_callback(GLFWwindow* win, int width, int height);
		static void _mouse_callback(GLFWwindow* win, double x, double y);
	};
}
