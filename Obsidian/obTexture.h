#pragma once
#include "obCore.h"
#include <vector>

namespace ob
{
	class texture
	{
	public:
		texture();
		texture(const std::string& path, int mode);
		texture(const texture& t);
		texture& operator=(const texture& t);
		~texture();
		std::string get_file();
		void set_file(const std::string& path);
		int get_handle();
		// Initializes this texture. Automatically called.
		void init();
		// Loads the texture into GL memory.
		void load();
		// Creates the texture buffer. Automatically called.
		void create_gl();
		// Deletes this texture in OpenGL.
		void delete_gl();
		void use(int TexUnit = 0);
		static std::vector<texture*> all_textures;
	private:
		std::string _path;
		uint _handle;
		bool _loaded;
		int _mode;
		unsigned char* _data;
	};


}