#include <raylib.h>
#include <raymath.h>

#define SCREEN_WIDTH	800
#define SCREEN_HEIGHT  	600
#define SCREEN_FPS		60

#define DELTA			(1.0f / SCREEN_FPS)
#define VELOCITY		100.0f

void moveRect(Vector2& position, Vector2& velocity) {

	Vector2 size = { 100, 100 };

	BeginDrawing();

	ClearBackground(BLACK);

	DrawRectangleV(position, size, RED);

	// Bounce of top & bottom
	if (position.y + size.y > SCREEN_HEIGHT ||
		position.y < 0) {
		velocity.y = -velocity.y;
	}

	// Bounce off sides
	if (position.x + size.x > SCREEN_WIDTH ||
		position.x < 0) {
		velocity.x = -velocity.x;
	}

	position = Vector2Add(position, velocity);

	EndDrawing();
}

int main() {

	Vector2 position = {0};

	Vector2 velocity = {
		VELOCITY * DELTA,
		VELOCITY * DELTA
	};

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "game");

	SetTargetFPS(SCREEN_FPS);

	while (!WindowShouldClose()) {

		moveRect(position, velocity);

	}

	CloseWindow();

	return 0;
}
