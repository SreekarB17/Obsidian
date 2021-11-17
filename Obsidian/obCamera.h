#pragma once
#include "obCore.h"
#include "glm/glm.hpp"


namespace ob
{
	class camera 
	{
	public:
		camera();
		glm::vec3 get_pos();
		void set_pos(glm::vec3 v);
		glm::vec3 get_rot();
		void set_rot(glm::vec3 v);
		const glm::mat4& get_model();
	private:
		friend class window;
		glm::vec3 _pos;
		glm::vec3 _rot;
		glm::mat4 _model;
		glm::vec3 _up;
		glm::vec3 _front;
		void _calc();
	};
}

