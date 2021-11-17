#pragma once
#include "obCore.h"
#include "glm/glm.hpp"

class shader
{

public:
	shader();
	shader(const char* vertexPath, const char* fragmentPath);
	void use();
	void set_mat4(const_string name, const glm::mat4& data);
	void set_vec4(const_string name, const glm::vec4& data);
	void set_vec3(const_string name, const glm::vec3& data);
	void set_vec2(const_string name, const glm::vec2& data);
	void set_int(const_string name, int data);
	int get_handle();
private:
	int _handle;
	const char* _filepath;
	void _check_err(unsigned int shader, const char* type);
	
};

