#include "obGraphics.h"
#include "obCore.h"
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "obShader.h"
#include "stbi.h"

extern uint ob::gp::VBO = 0;
extern uint ob::gp::VAO = 0;
extern uint ob::gp::EBO = 0;
extern bool ob::gp::_hasPrepared = false;

void ob::gp::graphics_prepare() {
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	bind_buffers(VBO, VAO, EBO);
	glBufferData(GL_ARRAY_BUFFER, 1000, nullptr, GL_DYNAMIC_DRAW);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, 1000, nullptr, GL_DYNAMIC_DRAW);
	stbi_set_flip_vertically_on_load(true);
	// load textures

	for (int i = 0; i < texture::all_textures.size(); i++)
	{
		texture::all_textures[i]->init();
	}
	_hasPrepared = true;


	
}

void ob::gp::bind_buffers(uint VBO, uint VAO, uint EBO) {
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
}

void ob::gp::draw_triangle(const glm::mat3x3& vertices, const glm::mat3x3& colors, int offset) {
	float vs[18] = {
			vertices[0].x, vertices[0].y, vertices[0].z, colors[0].x, colors[0].y, colors[0].z,
			vertices[1].x, vertices[1].y, vertices[1].z, colors[1].x, colors[1].y, colors[1].z,
			vertices[2].x, vertices[2].y, vertices[2].z, colors[2].x, colors[2].y, colors[2].z,
	};

	glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(vs), vs);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
}

// make procedurally generated
uint indices[] = {
	0, 2, 3,
	0, 2, 1
};

// this too
unsigned int cubeIndices[] = {
        /*Above ABC,BCD*/
        0,1,2,
        1,2,3,
 
        /*Following EFG,FGH*/
        4,5,6,
        5,6,7,
        /*Left ABF,AEF*/
        0,1,5,
        0,4,5,
        /*Right side CDH,CGH*/
        2,3,7,
        2,6,7,
        /*ACG,AEG*/
        0,2,6,
        0,4,6,
        /*Behind BFH,BDH*/
        1,5,7,
        1,3,7
};

void ob::gp::draw_rect(const glm::mat4x3& vertices, const glm::mat4x3& colors, int offset) {
	float vs[24] = {
		vertices[0].x, vertices[0].y, vertices[0].z, colors[0].x, colors[0].y, colors[0].z,
		vertices[1].x, vertices[1].y, vertices[1].z, colors[1].x, colors[1].y, colors[1].z,
		vertices[2].x, vertices[2].y, vertices[2].z, colors[2].x, colors[2].y, colors[2].z,
		vertices[3].x, vertices[3].y, vertices[3].z, colors[3].x, colors[3].y, colors[3].z,
	};
	glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(vs), vs);
	// change to bufferSubData
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
}

void ob::gp::draw_tex(const glm::mat4x3& vertices, const glm::mat4x3& colors, texture& tex, int offset) {
	float vs[32] = {
		vertices[0].x, vertices[0].y, vertices[0].z, colors[0].x, colors[0].y, colors[0].z, 1, 1,
		vertices[1].x, vertices[1].y, vertices[1].z, colors[1].x, colors[1].y, colors[1].z, 1, 0,
		vertices[2].x, vertices[2].y, vertices[2].z, colors[2].x, colors[2].y, colors[2].z, 0, 0,
		vertices[3].x, vertices[3].y, vertices[3].z, colors[3].x, colors[3].y, colors[3].z, 0, 1
	};
	glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(vs), vs);
	// change to bufferSubData
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

}

void ob::gp::draw_tex(const glm::mat4x3& vertices, texture& tex, int offset) {
	tex.use();
	float vs[32] = {
	vertices[0].x, vertices[0].y, vertices[0].z, 1, 1, 1, 1, 1,
	vertices[1].x, vertices[1].y, vertices[1].z, 1, 1, 1, 1, 0,
	vertices[2].x, vertices[2].y, vertices[2].z, 1, 1, 1, 0, 0,
	vertices[3].x, vertices[3].y, vertices[3].z, 1, 1, 1, 0, 1
	};
	glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(vs), vs);
	// change to bufferSubData
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

}

void ob::gp::draw_cube(const vertArray& vs, texture& tex, int ID) {
	tex.use();
	auto a = calc_face_normals(vs);
	// 8 vertices with 8 values each (position, normal, tex coord)
	float vertices[64] {
		vs[0].x, vs[0].y, vs[0].z, a[0].r, a[0].g, a[0].b, 1, 1,
		vs[1].x, vs[1].y, vs[1].z, a[1].r, a[1].g, a[1].b, 1, 0,
		vs[2].x, vs[2].y, vs[2].z, a[2].r, a[2].g, a[2].b, 0, 0,
		vs[3].x, vs[3].y, vs[3].z, a[3].r, a[3].g, a[3].b, 0, 1,
		vs[4].x, vs[4].y, vs[4].z, a[4].r, a[4].g, a[4].b, 0, 0,
		vs[5].x, vs[5].y, vs[5].z, a[5].r, a[5].g, a[5].b, 0, 1,
		vs[6].x, vs[6].y, vs[6].z, a[6].r, a[6].g, a[6].b, 1, 1,
		vs[7].x, vs[7].y, vs[7].z, a[7].r, a[7].g, a[7].b, 1, 0,

	};

	uint is[36];
	for (int i = 0; i < 36; i++) {
		is[i] = cubeIndices[i] + (ID * 8);
	}

	glBufferSubData(GL_ARRAY_BUFFER, (GLintptr)ID * 256, sizeof(vertices), vertices);
	glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, (GLintptr)ID * 144, sizeof(is), is);
}

template<typename T, int a>
std::array<T, a> ob::gp::calc_face_normals(std::array<T, a> verts) {
	// index a - 1 will be the last element
	std::array<T, a> r;
	// first iteration, requires to go to end of array so is seperate
	r[0] = glm::normalize(glm::cross(verts[1] - verts[0], verts[a-1] - verts[0]));
	for (size_t i = 1; i < a - 1; i++)
	{
		r[i] = glm::normalize(glm::cross(verts[i + 1] - verts[i], verts[i - 1] - verts[i]));
	}
	// last iteration, requires to go to the beginning of array so is seperate
	r[a-1] = glm::normalize(glm::cross(verts[1] - verts[0], verts[a - 1] - verts[0]));
	return r;
}



