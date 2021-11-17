#include "obTexture.h"
#include "glad/glad.h"
#include "stbi.h"
#include "obGraphics.h"
#include "obWindow.h"

using namespace ob;
std::vector<texture*> texture::all_textures;

const float texCoords[] = {
	0.0f, 0.0f,  // lower-left corner  
	1.0f, 0.0f,  // lower-right corner
	0.5f, 1.0f   // top-center corner
};

#pragma warning (push)
#pragma warning (disable : 26495)
texture::texture() {
	
}
#pragma warning (pop)

texture::texture(const std::string& path, int mode) : _handle(0), _path(path), _mode(mode) {
	all_textures.push_back(this);
	if (ob::gp::_hasPrepared)
		init();
}

ob::texture::texture(const texture& t) : _handle(0), _path(t._path), _mode(t._mode) {
	all_textures.push_back(this);
	if (ob::gp::_hasPrepared)
		init();
}

texture& ob::texture::operator=(const texture& t) {
	_path = t._path;
	_mode = t._mode;
	load();
	return *this;
}

ob::texture::~texture() {
	glDeleteTextures(1, &_handle);
}

std::string texture::get_file() {
	return _path;
}

void texture::set_file(const std::string& path) {
	_path = path;
	if (_loaded)
		load();
}

int texture::get_handle() {
	return _handle;
}

void texture::init() {
	create_gl();
	load();
}

void texture::load() {
	int width, height, channels;
	unsigned char* data;
	data = stbi_load(_path.c_str(), &width, &height, &channels, 0);
	_data = data;
	if (!data)
		ob::ob_err("Could not load texture. Filepath: " + _path);
	if (_mode == GL_TEXTURE_2D)
	{

		glBindTexture(GL_TEXTURE_2D, _handle);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		if (data)
		{
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
			int glFormat = 0;
			switch (channels)
			{
			case 1:
				glFormat = GL_RED;
				break;
			case 2:
				glFormat = GL_RG;
				break;
			case 3:
				glFormat = GL_RGB;
				break;
			case 4:
				glFormat = GL_RGBA;
				break;
			}
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, glFormat, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);
		}
	}
	else if (_mode == GL_TEXTURE_CUBE_MAP)
	{
		// currently loads the same texture onto each side
		glBindTexture(GL_TEXTURE_CUBE_MAP, _handle);
		for (int i = 0; i < 6; i++)
		{
			glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		}
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	}
	else if (_mode == GL_TEXTURE_3D)
	{
		glBindTexture(GL_TEXTURE_3D, _handle);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		if (data)
		{
			// make SubTexImage2D
			glTexImage3D(GL_TEXTURE_3D, 0, GL_RGB, width, height, 0, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_3D);
		}
	}
	_loaded = true;
	free(data);
}

void texture::create_gl() {
	glGenTextures(1, &_handle);
}

void texture::delete_gl() {
	glDeleteTextures(1, &_handle);
}

void texture::use(int TexUnit) {
	glActiveTexture(GL_TEXTURE0 + TexUnit);
	glBindTexture(GL_TEXTURE_2D, _handle);
}
