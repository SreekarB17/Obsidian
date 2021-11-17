#include "obShader.h"
#include "glad/glad.h"
#include "glfw/glfw3.h"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

#pragma warning( push )
#pragma warning( disable : 26495 )
shader::shader() {
#pragma warning( pop ) 
	
}

shader::shader(const char* vertexPath, const char* fragmentPath) {
	// thanks to https://learnopengl.com/Getting-started/Shaders for code
	std::string vertexCode;
	std::string fragmentCode;
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;
	// ensure ifstream objects can throw exceptions:
	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try {
		// open files
		vShaderFile.open(vertexPath);
		fShaderFile.open(fragmentPath);
		std::stringstream vShaderStream, fShaderStream;
		// read file's buffer contents into streams
		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();
		// close file handlers
		vShaderFile.close();
		fShaderFile.close();
		// convert stream into string
		vertexCode = vShaderStream.str();
		fragmentCode = fShaderStream.str();
	}
	catch (std::ifstream::failure&) {
		ob::ob_err("Shader file not succesfuly read.\n");
	}
	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();
	// 2. compile shaders
	unsigned int vertex, fragment;
	// vertex shader
	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vShaderCode, NULL);
	glCompileShader(vertex);
	_check_err(vertex, "Vertex");
	// fragment Shader
	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment, 1, &fShaderCode, NULL);
	glCompileShader(fragment);
	_check_err(fragment, "Fragment");
	// shader Program
	_handle = glCreateProgram();
	glAttachShader(_handle, vertex);
	glAttachShader(_handle, fragment);
	glLinkProgram(_handle);
	_check_err(_handle, "Program");
	// delete the shaders as they're linked into our program now and no longer necessary
	glDeleteShader(vertex);
	glDeleteShader(fragment);


}

void shader::use() {
	glUseProgram(_handle);
}

void shader::set_mat4(const_string name, const glm::mat4& data) {
	glUniformMatrix4fv(glGetUniformLocation(_handle, name.c_str()), 1, GL_FALSE, glm::value_ptr(data));
}

void shader::set_vec4(const_string name, const glm::vec4& data) {
	glUniform4f(glGetUniformLocation(_handle, name.c_str()), data.x, data.y, data.z, data.w);
}

void shader::set_vec3(const_string name, const glm::vec3& data) {
	glUniform3f(glGetUniformLocation(_handle, name.c_str()), data.x, data.y, data.z);
}

void shader::set_vec2(const_string name, const glm::vec2& data) {
	glUniform2f(glGetUniformLocation(_handle, name.c_str()), data.x, data.y);
}	

void shader::set_int(const_string name, int data) {
	glUniform1i(glGetUniformLocation(_handle, name.c_str()), data);
}

int shader::get_handle() {
	return _handle;
}

void shader::_check_err(unsigned int shader, const char* type) {
	int success;
	char infoLog[1024];
	if (type != "Program")
	{
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			glGetShaderInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "[OB]" << type << " shader compilation error: " << infoLog << "\n";
		}
	}
	else
	{
		glGetProgramiv(shader, GL_LINK_STATUS, &success);
		if (!success)
		{
			glGetProgramInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "[OB]" << " Program linking error: " << infoLog << "\n";
		}
	}
}


 