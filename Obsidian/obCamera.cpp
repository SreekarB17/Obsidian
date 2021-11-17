#include "obCamera.h"
#include "glm/gtc/matrix_transform.hpp"

ob::camera::camera() : _pos(0), _rot(0)
{
	_calc();
}


glm::vec3 ob::camera::get_pos()
{
	return _pos;
}

void ob::camera::set_pos(glm::vec3 v)
{
	_pos = v;
	_calc();
}

glm::vec3 ob::camera::get_rot()
{
	return _rot;
}

// TODO: doesn't rotate properly
void ob::camera::set_rot(glm::vec3 v)
{
	_rot = v;
	_calc();
}

const glm::mat4& ob::camera::get_model()
{
	return _model;
}

void ob::camera::_calc()
{
	_model = mat4identity;
	_model = glm::rotate(_model, _rot.x, glm::vec3(1,0,0)) * glm::rotate(_model, _rot.y, glm::vec3(0, 1, 0)) * glm::rotate(_model, _rot.z, glm::vec3(0, 0, 1));
	_model = glm::translate(_model, _pos);
}
