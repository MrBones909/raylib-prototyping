#include <vector>

#include <raylib.h>
#include <raymath.h>

#define SCREEN_WIDTH	800
#define SCREEN_HEIGHT  	600
#define SCREEN_FPS		60

#define DELTA			(1.0f / SCREEN_FPS)
#define VELOCITY		100.0f

class Rect {

	Color color;
	Vector2 size;
	Vector2 position;
	Vector2 velocity;

	Rectangle box;

	void setVelocity(float velocity) {

		this->velocity = {
			velocity * DELTA,
			velocity * DELTA
		};

	}

	void setBox() {

		box = {position.x, position.y, size.x, size.y};

	}

public:

	Rectangle getBox() {

		return box;

	}

	// Setters
	/* TODO: Figure out if needed
	void setSize(float p_w, float p_h) {

		this->size = {p_w, p_h};

	}

	void setPosition(float p_x, float p_y) {

		this->position = {p_x, p_y};

	}
	*/

	void bounce(const std::vector<Rectangle>& boxes) {

		DrawRectangleV(position, size, color);
		setBox();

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

		// Bounce off other rectangles
		for (int i = 0; i < boxes.size() - 1; i++) {

			int curr = i;
			int next = i + 1;

			if (CheckCollisionRecs(boxes[curr], boxes[next])) {

				Rectangle collisionRect = GetCollisionRec(boxes[curr], boxes[next]);
				DrawRectangleRec(collisionRect, DARKPURPLE);

			}
		}

		position = Vector2Add(position, velocity);
		box.x = position.x;
		box.y = position.y;

	}

	Rect(Color color, Vector2 size, Vector2 position, float velocity) {

		this->color = color;
		this->size = size;
		this->position = position;

		setVelocity(velocity);

	}

};


int main() {

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "game");

	SetTargetFPS(SCREEN_FPS);

	Rect red = Rect(RED, {100, 100}, {0}, VELOCITY);

	Rect blue = Rect(BLUE, {100, 100}, {400, 400}, VELOCITY);

	while (!WindowShouldClose()) {

		BeginDrawing();

		ClearBackground(BLACK);

		std::vector<Rectangle> boxes = { red.getBox(), blue.getBox() };

		red.bounce(boxes);
		blue.bounce(boxes);

		EndDrawing();

	}

	CloseWindow();

	return 0;
}
