#include "game.h"

game::game() {

	screenWidth = 1000;
	screenHeight = 600;
	world = nullptr;
	rotacion = 0.0f;
	posiniX = screenWidth / 2;
	posiniY = 50.0f;
}

game::~game() {
	delete world;
}
// Crea una nueva caja física en el mundo con la posición y rotación actuales	
void game::crearbox() {

	float scale = 30.0f;

	b2BodyDef bodyDef;
	bodyDef.type = b2_dynamicBody;

	bodyDef.position.Set(posiniX / scale, posiniY / scale);
	bodyDef.angle = rotacion;

	b2Body* body = world->CreateBody(&bodyDef);

	float ancho = 0.5f;
	float alto = 0.5f;

	b2PolygonShape shape;
	shape.SetAsBox(ancho, alto);

	b2FixtureDef fixtureDef;
	fixtureDef.shape = &shape;
	fixtureDef.density = 1.0f;
	fixtureDef.friction = 0.3f;

	body->CreateFixture(&fixtureDef);

	PhysicsBox caja;
	caja.body = body;
	caja.width = ancho;
	caja.height = alto;
	caja.color = { 80, 60, 180, 255 };

	cajas.push_back(caja);
}

// Dibuja una previsualización de la caja que se va a crear	
void game::preview() {

	float scale = 30.0f;

	float ancho = 0.5f;
	float alto = 0.5f;

	Rectangle cuadrado;
	cuadrado.x = posiniX;
	cuadrado.y = posiniY;
	cuadrado.width = ancho * 2 * scale;
	cuadrado.height = alto * 2 * scale;

	Vector2 origen;
	origen.x = ancho * scale;
	origen.y = alto * scale;

	DrawRectanglePro(cuadrado,origen,rotacion * RAD2DEG,Fade(WHITE, 0.5f));
}
// Dibuja todas las cajas físicas en el mundo	

void game::dibujar() {

	float scale = 30.0f;

	for (int i = 0; i < cajas.size(); i++) {

		PhysicsBox& caja = cajas[i];
		b2Body* body = caja.body;

		b2Vec2 pos = body->GetPosition();
		float angle = body->GetAngle();

		Rectangle cuadrado;
		cuadrado.x = pos.x * scale;
		cuadrado.y = pos.y * scale;
		cuadrado.width = caja.width * 2 * scale;
		cuadrado.height = caja.height * 2 * scale;

		Vector2 origen;
		origen.x = caja.width * scale;
		origen.y = caja.height * scale;

		DrawRectanglePro(cuadrado,origen,angle * RAD2DEG,caja.color);
	}
}
// Configura la ventana, el mundo físico y ejecuta el juego	
void game::run() {

	InitWindow(screenWidth, screenHeight, "MAVI II: MAVIX DESPIERTA");
	SetTargetFPS(60);

	float scale = 30.0f;

	// mundo físico
	b2Vec2 gravity(0.0f, 9.8f);
	world = new b2World(gravity);

	// suelo
	b2BodyDef groundDef;
	groundDef.type = b2_staticBody;
	groundDef.position.Set((screenWidth / 2) / scale, (screenHeight - 40) / scale);

	b2Body* groundBody = world->CreateBody(&groundDef);

	b2PolygonShape groundShape;
	groundShape.SetAsBox((screenWidth / 2) / scale, 20.0f / scale);

	groundBody->CreateFixture(&groundShape, 0.0f);

	while (!WindowShouldClose()) {

		
		if (IsKeyDown(KEY_LEFT)) {
			rotacion= rotacion - 0.05f;
		}
		if (IsKeyDown(KEY_RIGHT)) {
			rotacion = rotacion + 0.05f;
		}

		if (IsKeyPressed(KEY_SPACE)) {
			crearbox();
		}

		// física
		world->Step(1.0f / 60.0f, 6, 2);

		
		BeginDrawing();
		ClearBackground(WHITE);
		DrawRectangleGradientV(0, 0, screenWidth, screenHeight, { 80, 110, 240, 255 },{ 120, 150, 255, 255 });
		dibujar();
		preview();

		
		DrawText(TextFormat("Rotacion: %.2f", rotacion), 10, 10, 20, WHITE);

		EndDrawing();
	}

	CloseWindow();
}