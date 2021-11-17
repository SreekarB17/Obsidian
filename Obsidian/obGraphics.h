#pragma once

#include "obCore.h"
#include "glm/glm.hpp"
#include "obTexture.h"


namespace ob
{
	namespace gp {
		typedef std::array<glm::vec3, 8> vertArray;
		extern uint VBO, VAO, EBO;
		extern bool _hasPrepared;
		void graphics_prepare();
		void bind_buffers(uint VBO, uint VAO, uint EBO);
		obdep
		void draw_triangle(const glm::mat3x3& vertices, const glm::mat3x3& colors, int offset);
		obdep 
		void draw_rect(const glm::mat4x3& vertices, const glm::mat4x3& colors, int offset);
		void draw_tex(const glm::mat4x3& vertices , const glm::mat4x3& colors, texture& tex, int offset);
		void draw_tex(const glm::mat4x3& vertices, texture& tex, int offset);
		void draw_cube(const vertArray& vs, texture& tex, int ID);
		template<typename T, int a>
		std::array<T, a> calc_face_normals(std::array<T, a> verts);

		//constexpr vertA
	}
}