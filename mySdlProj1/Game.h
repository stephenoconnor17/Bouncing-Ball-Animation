#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include "Ball.h"
#define SCREEN_WIDTH 1080
#define SCREEN_HEIGHT 720

class Game {
public:
	Game();
	~Game();
	bool init(const char* title);
	void exit();
	void loop();
private:
	void populateBalls(int count);

	void processInput();
	void update();
	void render();
	bool isRunning;

	Uint64 lastFrameTime;

	SDL_Renderer* renderer;
	SDL_Window* window;

	std::vector<Ball> balls;
};
