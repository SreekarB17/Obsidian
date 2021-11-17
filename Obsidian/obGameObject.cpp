#include "obGameObject.h"
#include "glad/glad.h"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "obWindow.h"
#include "obGraphics.h"

// VertexHelper, basically used for getting a vec4(1) with certain signs
#define vpr(a,b,c) glm::vec4(##a 0.5f, ##b 0.5f, ##c 0.5f, 0.5f)

using namespace ob;
int ob::game_object::_count = 0;

void ob::game_object::_default_init()
{
	_id = _count++;
}

ob::game_object::game_object() : _tex(default_asset, GL_TEXTURE_2D), _pos(0), _rot(0), _scale(1)
{
	_default_init();
}

ob::game_object::game_object(const texture& t) : _tex(t), _pos(0), _rot(0), _scale(1)
{
	_default_init();
}

ob::game_object::game_object(const texture& t, glm::vec3 pos) : _tex(t), _pos(pos), _rot(0), _scale(1)
{
	_default_init();
}

ob::game_object::game_object(const texture& t, glm::vec3 pos, glm::vec3 rot, glm::vec3 scale) : _tex(t), _pos(pos), _rot(rot), _scale(scale)
{
	_default_init();
}

game_object& ob::game_object::operator=(game_object& other) {
	_parent = other._parent;
	_pos = other._pos;
	_rot = other._rot;
	_scale = other._scale;
	_transform = other._transform;
	_tex = other._tex;
	return *this;
}

glm::vec3 ob::game_object::get_pos()
{
	return  _pos;
}

glm::vec3 ob::game_object::get_rot()
{
	return _rot;
}

glm::vec3 ob::game_object::get_scale()
{
	return _scale;
}

const texture& ob::game_object::get_tex()
{
	return _tex;
}

void ob::game_object::set_pos(glm::vec3 pos)
{
	_pos = pos;
}

void ob::game_object::set_rot(glm::vec3 rot)
{
	_rot = rot;
}

void ob::game_object::set_scale(glm::vec3 scale)
{
	_scale = scale;
}

void ob::game_object::set_tex(const texture& tex)
{
	_tex = tex;
	_tex.delete_gl();
	_tex.load();
}

constexpr uint indices[] = {
	0, 1, 3,
	1, 2, 3
};

// this too
constexpr uint cubeIndices[] = {
	// front
	0, 1, 2,
	2, 3, 0,
	// right
	1, 5, 6,
	6, 2, 1,
	// back
	7, 6, 5,
	5, 4, 7,
	// left
	4, 0, 3,
	3, 7, 4,
	// bottom
	4, 5, 1,
	1, 0, 4,
	// top
	3, 2, 6,
	6, 7, 3
};

void ob::game_object::draw()
{	
	// TODO: This assumes that the gameobject is a perfect cube.

	_transform = glm::scale(mat4identity, _scale);
	_transform = glm::rotate(_transform, _rot.x, glm::vec3(1, 0, 0)) * 
				 glm::rotate(_transform, _rot.y, glm::vec3(0, 1, 0)) * 
		         glm::rotate(_transform, _rot.z, glm::vec3(0, 0, 1));
	_transform = glm::translate(_transform, _pos);

	// note: techincally the distance is <so2.x> * sqrt(3). however, the formula used for calculating vertex positions requires a normalized vector, and in the
	// case of a vector with all elements set to 1, the normalized form has all elements set to 1/sqrt(3).
	float dist = _scale.x * 0.5f;


	// probably _pos + <direction to corner> * <distance to corner>
	warn_disable(4002)
	
	gp::vertArray vs = {
		glm::vec3(_transform * vpr(-, , -)),  glm::vec3(_transform *   vpr(-, , )),
		glm::vec3(_transform * vpr(, , -)),   glm::vec3(_transform *   vpr(, , , )),
		glm::vec3(_transform * vpr(-, -, -)),  glm::vec3(_transform *  vpr(-, -, )),
		glm::vec3(_transform * vpr(, -, -)),  glm::vec3(_transform *   vpr(, -, ))				  
	};
	warn_restore()

	gp::draw_cube(vs, _tex, _id);
}

