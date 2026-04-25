#ifndef NDEBUG
#include <vld.h>
#endif

#include "raylib.h"
#ifndef GAME_H
#define GAME_H

#include <box2d.h>
#include <raylib.h>
#include <vector>

class game {

private:
	struct PhysicsBox {
		b2Body* body;
		float width;
		float height;
		Color color;
	};
	void crearbox();
	void dibujar();
	void preview();
	int screenWidth;
	int screenHeight;
	b2World* world;
	std::vector<PhysicsBox> cajas;
	float posiniX;
	float posiniY;
	float rotacion;

public:

	game();
	~game();
	void run();


};

#endif