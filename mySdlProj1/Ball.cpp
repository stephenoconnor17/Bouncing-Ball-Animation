#include "Ball.h"
#include <random>

float randomFloat(float min, float max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

Ball::Ball(float x, float y, float radius, std::vector<Ball>* balls) : x(x), y(y), radius(radius) , balls(balls){
    vel.x = randomFloat(-400, 400);
    vel.y = randomFloat(-580, 580);
	lastPosition = Vector2(x, y);

	Uint8 r = static_cast<Uint8>(randomFloat(25, 255));
    Uint8 g = static_cast<Uint8>(randomFloat(25, 255));
    Uint8 b = static_cast<Uint8>(randomFloat(25, 255));
	rgb = Vector3{r,g,b};
}
Ball::~Ball() {}

void Ball::drawFilledCircle(SDL_Renderer* renderer, float cx, float cy, float radius)
{
    int iradius = (int)radius;

    for (int y = -iradius; y <= iradius; y++) {
        for (int x = -iradius; x <= iradius; x++) {
            if (x * x + y * y <= iradius * iradius) {
                SDL_RenderPoint(renderer,
                    cx + (float)x,
                    cy + (float)y
                );
            }
        }
    }
}

void Ball::render(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, rgb.r, rgb.g,rgb.b, 255); // Blues color
    drawFilledCircle(renderer, x, y, radius);

    int i = 15;
    for(auto& pos : trailPositions) {
		Uint8 alpha = static_cast<Uint8>(255 / (16-i));
        SDL_SetRenderDrawColor(renderer, rgb.r, rgb.g, rgb.b, alpha); // Transparent blue for trail

		float trailRadius = radius * (static_cast<float>(i) / 15.0f);
        drawFilledCircle(renderer, pos.x, pos.y, trailRadius);
		i--;
	}
}


void Ball::setVelocity(float vx, float vy) {
	// Set ball velocity here
    vel.x = vx;
    vel.y = vy;
}

void Ball::setPosition(float x, float y) {
	this->x = x;
	this->y = y;
}

void Ball::update(float deltaTime) {
    // Update ball position or state here
    //boundary collision
    if((x + radius >= 1080 && vel.x > 0.0f) || (x - radius <= 0 && vel.x < 0.0f)) {
		setVelocity(-vel.x, vel.y);
	}
    if ((y + radius >= 720 && vel.y > 0.0f) || (y - radius <= 0 && vel.y < 0.0f)) {
		setVelocity(vel.x, -vel.y);
    }

    for (int i = 0; i < balls->size(); i++) {
        Ball& other = (*balls)[i];
        if (&other > this) {  // Only process each pair once
            float dx = other.x - x;
            float dy = other.y - y;
            float distanceSq = dx * dx + dy * dy;
            float radiusSum = radius + other.radius;
            if (distanceSq <= radiusSum * radiusSum) {
                // Simple elastic collision response
                setVelocity(-vel.x, -vel.y);
            }
        }
    }

    setPosition(this->x + (this->vel.x * deltaTime), this->y + (this->vel.y * deltaTime));

	float dx = x - lastPosition.x;
	float dy = y - lastPosition.y;
    if(dx*dx + dy*dy >= 80.0f) { // Only add to trail if moved enough
        lastPosition.x = x;
        lastPosition.y = y;
        // Add current position to trail
        trailPositions.push_front(Vector2(x, y));
        if(trailPositions.size() > trailLength) {
            trailPositions.pop_back();
        }
	}
}
