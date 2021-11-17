#include "obCollision.h"
#include "glm/gtc/matrix_transform.hpp"

using namespace ob;

bool ob::point_in_box(box_collision* a, glm::vec3 pa) {
	//rotated point

	glm::mat4 rotm = glm::rotate(mat4identity, a->get_rot().x, glm::vec3(1, 0, 0)) *
		glm::rotate(mat4identity, a->get_rot().y, glm::vec3(0, 1, 0)) *
		glm::rotate(mat4identity, a->get_rot().z, glm::vec3(0, 0, 1));
	glm::vec4 p = glm::vec4(pa, 1) * glm::inverse(rotm);
	bool b = (a->get_pos().x - a->scale_over2().x) <= p.x && p.x <= (a->get_pos().x + a->scale_over2().x) &&
			 (a->get_pos().y - a->scale_over2().y) <= p.y && p.y <= (a->get_pos().y + a->scale_over2().y) &&
			 (a->get_pos().z - a->scale_over2().z) <= p.z && p.z <= (a->get_pos().z + a->scale_over2().z);
	return b;
}

bool ob::vec3_less_than(glm::vec3 a, glm::vec3 b) {
	return a.x < b.x && a.y < b.y && a.z < b.z;
}
bool ob::vec3_greater_than(glm::vec3 a, glm::vec3 b) {
	return a.x > b.x && a.y > b.y && a.z > b.z;
}

ob::collision::collision() : _pos(0), _rot(0), _scale(1), _scaleover2(0.5f), _transform(mat4identity), _inv_trans(mat4identity), AABB{_pos, glm::vec3(0.5f)}
{
}

ob::collision::collision(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale) : _pos(pos), _rot(rot), _scale(scale), _scaleover2(scale * 0.5f), AABB{pos, scale * 0.5f}
{
	_update_transform();
}

glm::vec3 ob::collision::get_pos() {
	return _pos;
}

void ob::collision::set_pos(glm::vec3 a) {
	_pos = a;
}

glm::vec3 ob::collision::get_rot() {
	return _rot;
}

void ob::collision::set_rot(glm::vec3 a) {
	_rot = a;
}

glm::vec3 ob::collision::get_scale() {
	return _scale;
}

void ob::collision::set_scale(glm::vec3 a) {
	_scale = a;
	_scaleover2 = a * 0.5f;
}

glm::vec3 ob::collision::scale_over2() {
	return _scaleover2;
}

glm::mat4 ob::collision::transform() {
	return _transform;
}

glm::mat4 ob::collision::inv_transform() {
	return _inv_trans;
}

void ob::collision::_update_transform() {
	_transform = glm::scale(mat4identity, _scale);
	_transform = glm::rotate(_transform, _rot.x, glm::vec3(1, 0, 0))
				*glm::rotate(_transform, _rot.y, glm::vec3(0, 1, 0))
				*glm::rotate(_transform, _rot.z, glm::vec3(0, 0, 1));
	_transform = glm::translate(_transform, _pos);
	_inv_trans = glm::inverse(_transform);
}

ob::sphere_collision::sphere_collision() : collision(glm::vec3(0), glm::vec3(0), glm::vec3(1)), _radius(1) {
}

ob::sphere_collision::sphere_collision(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale, float radius) : collision(pos, rot, scale), _radius(radius) {
}

float ob::sphere_collision::get_radius() {
	return _radius;
}

void ob::sphere_collision::set_radius(float a) {
	_radius = a;
}

ob::box_collision::box_collision() : collision(glm::vec3(0), glm::vec3(0), glm::vec3(1)) {}

ob::box_collision::box_collision(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale) : collision(pos, rot, scale) {}
