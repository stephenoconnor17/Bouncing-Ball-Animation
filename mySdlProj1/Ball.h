#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <deque>
#include "Vector2.h"
#include "Vector3.h"

class Ball {
private:
	float x, y;
	float radius;
	Vector3 rgb;
	std::deque<Vector2> trailPositions;
	std::vector<Ball>* balls;
	Vector2 lastPosition;
	const int trailLength = 80;

	public:
	Ball(float x, float y, float radius, std::vector<Ball>* balls);
	Vector2 vel;
	~Ball();

	void update(float deltaTime);
	void render(SDL_Renderer* renderer);
	void setVelocity(float vx, float vy);
	void setPosition(float x, float y);
	void drawFilledCircle(SDL_Renderer* renderer, float cx, float cy, float radius);
};