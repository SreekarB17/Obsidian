#pragma once
#include "obCore.h"
#include "glm/glm.hpp"
#define vpr(a,b,c) glm::vec4(##a 0.5f, ##b 0.5f, ##c 0.5f, 0.5f)

namespace ob
{
	class collision;
	class box_collision;
	class sphere_collision;
	template<typename _A, typename _B>
	struct collision_helper;

	struct aligned_box {
		glm::vec3 center, size;
	};

	class collision {
	public:
		aligned_box AABB;
		collision();
		collision(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale);
		glm::vec3 get_pos();
		void set_pos(glm::vec3 a);
		glm::vec3 get_rot();
		void set_rot(glm::vec3 a);
		glm::vec3 get_scale();
		void set_scale(glm::vec3 a);
		glm::vec3 scale_over2();
		glm::mat4 transform();
		glm::mat4 inv_transform();
		// cube radius is distance from center of cube to center of one of the faces
		// For cubes, AABB should be a cube where the radius is sqrt(3)*<radius>, which is the same as the distance from the center of the cube to the corner

	protected:
		friend struct collision_helper<box_collision, box_collision>;
		glm::vec3 _pos;
		glm::vec3 _rot;
		glm::vec3 _scale;
		glm::vec3 _scaleover2;
		glm::mat4 _transform;
		glm::mat4 _inv_trans;
		void _update_transform();
	};

	class sphere_collision : public collision {
	public:
		sphere_collision();
		sphere_collision(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale, float radius);
		float get_radius();
		void set_radius(float a);
	private:
		float _radius;
	};

	class box_collision : public collision {
	public:
		box_collision();
		box_collision(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale);
	};

	bool point_in_box(box_collision* a, glm::vec3 pa);

	// TODO: maybe make this into a class, also maybe use smart pointers
	template<typename _A = collision, typename _B = _A>
	struct collision_data {
		_A* a;
		_B* b;
		glm::vec3 normal;
		bool was_collision;
	};

	template<typename _A, typename _B>
	struct collision_helper {
		friend class collision;
		inline static collision_data<_B, _A> data(_A* b, _B* a) {
			return collision_helper<_B, _A>::data(a, b);
		}
	};

	template<>
	struct collision_helper<aligned_box, aligned_box> {
		inline static collision_data<aligned_box> data(aligned_box* a, aligned_box* b) {
			bool was_col = abs(a->center.x - b->center.x) < a->size.x + b->size.x &&
				abs(a->center.y - b->center.y) < a->size.y + b->size.y &&
				abs(a->center.z - b->center.z) < a->size.z + b->size.z;
			// TODO: this normal currently just shoots 'b' backwards which isnt fully accurate
			// USE CALC_FACE_NORMALS FROM GRAPHICS FILE!!!!
			return collision_data<aligned_box>{a, b, glm::normalize(b->center - a->center), was_col};
		}
	};

	// brute force, just checks if any of the vertices in the other box and vice versa
	// TODO: assumes perfect cube
	template<>
	struct collision_helper<box_collision, box_collision> {
		friend class collision;
		static inline collision_data<box_collision, box_collision> data(box_collision* a, box_collision* b) {
			// TODO: only check closest vertex
			// TODO: doesn't work, I think problem is with vertex generation.
			// TODO: maybe use cross product method (favorited on browser in math folder)
			a->_update_transform();
			bool was_col = false;
			warn_disable(4002)
			glm::vec3 vs_a[8] = {
				glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, , -))),  glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, ,))),
				glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, , -))),   glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, , ,))),
				glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, -, -))), glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, -,))),
				glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, -, -))),  glm::vec3(a->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, -,)))
			};
			glm::vec3 vs_b[8] = {
				glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, , -))),  glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, ,))),
				glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, , -))),   glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, , ,))),
				glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, -, -))), glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(-, -,))),
				glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, -, -))),  glm::vec3(b->_transform * (glm::vec4(a->get_pos() + a->get_scale(), 1) * vpr(, -,)))
			};
			warn_restore()
			if (point_in_box(a, b->get_pos()) || point_in_box(b, a->get_pos())) {
				was_col = true;
				goto ret;
			}
			for (int i = 0; i < 8; i++) {
				if (point_in_box(b, vs_b[i]) || point_in_box(a, vs_a[i])) {
					was_col = true;
					goto ret;
				}
			}
			// TODO: calculate normal
			ret:
			return collision_data<box_collision, box_collision>(a, b, glm::vec3(1), was_col);
		};
	};

	template<>
	struct collision_helper<sphere_collision, sphere_collision> {
		static inline collision_data<sphere_collision, sphere_collision> data(sphere_collision* a, sphere_collision* b) {
			return collision_data<sphere_collision, sphere_collision>{
				a,
				b,
				glm::normalize(b->get_pos() - a->get_pos()),
				glm::distance(a->get_pos(), b->get_pos()) <= a->get_radius() + b->get_radius()
			};
		};
	};

	template<>
	struct collision_helper<sphere_collision, box_collision> {
		inline static collision_data<sphere_collision, box_collision> data(sphere_collision* a, box_collision* b) {
			return collision_data<sphere_collision, box_collision>();
		}
	};

	bool vec3_less_than(glm::vec3 a, glm::vec3 b);
	bool vec3_greater_than(glm::vec3 a, glm::vec3 b);

}
