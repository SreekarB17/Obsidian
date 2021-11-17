#include "Obsidian.h"

#include <iostream>

using namespace ob;
using namespace gp;
using namespace glm;

int main() {

	window Window = window(glm::vec2(1920, 1080), "name", 0);
	texture t = texture(default_asset, GL_TEXTURE_2D);

	Window.run();
	Window.get_shader().set_int("texture0", 0);
	float fa = 0;
	game_object gameobject(t, glm::vec3(0), glm::vec3(0), glm::vec3(1, 1, 1));
	game_object gameobject2(t, glm::vec3(0, 0.51f, 0), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));
	
	box_collision a = box_collision(glm::vec3(0), glm::vec3(0), glm::vec3(2));
	box_collision b = box_collision(glm::vec3(0, 0.51f, 0), glm::vec3(0, 0, 0), glm::vec3(2));

	glm::vec4 x(2.5f);
	glm::vec3 y = glm::vec3(x);


	Window.cam()->set_rot(glm::vec3(0.3f, 0, 0));
	while (Window.loop())
	{
		//std::cout << collision_helper<box_collision, box  -_collision>::data(&a, &b).was_collision;
		gameobject.draw();
		gameobject2.draw();
		fa += Window.delta_time();

		gameobject.set_pos(gameobject.get_pos() + -0.051f * glm::vec3(Window.is_key_down(short('A')) - Window.is_key_down(short('D')), 0,
															Window.is_key_down(short('W')) - Window.is_key_down(short('S'))));
		a.set_pos(gameobject.get_pos());
		if (collision_helper<box_collision, box_collision>::data(&a, &b).was_collision) {
			gameobject.set_rot(gameobject.get_rot() + glm::vec3(fa));
		}
		else {
			gameobject.set_rot(glm::vec3(0));
		}
		Window.cam()->set_rot(glm::vec3(sin(fa) / 2.f, 0, 0));
	}
} 