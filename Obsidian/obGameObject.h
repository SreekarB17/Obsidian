#pragma once
#include "glm/glm.hpp"
#include "obObject.h"
#include "obTexture.h"

namespace ob
{
	class game_object : public object
	{
	public:
		static std::vector<game_object*> _allGameObjects;
		game_object();
		game_object(const texture& t);
		game_object(const texture& t, glm::vec3 pos);
		game_object(const texture& t, glm::vec3 pos, glm::vec3 rot, glm::vec3 scale);
		virtual game_object& operator=(game_object& other);
		glm::vec3 get_pos();
		glm::vec3 get_rot();
		glm::vec3 get_scale();
		const texture& get_tex();
		void set_pos(glm::vec3 pos);
		void set_rot(glm::vec3 rot);
		void set_scale(glm::vec3 scale);
		void set_tex(const texture& tex);
		void draw();
		void destroy();
	private:
		void _default_init();
		glm::vec3 _pos;
		glm::vec3 _rot;
		glm::vec3 _scale;
		glm::mat4 _transform;
		int _id = 0;
		static int _count;
		static constexpr int _size_in_buffer = 128;
		texture _tex;
	};
}

