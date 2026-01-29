#include "Game.h"

Game::Game() : window(nullptr),renderer(nullptr), isRunning(false), lastFrameTime(0) {

}

Game::~Game() {}

void Game::populateBalls(int count) {
	for (int i = 0; i < count; ++i) {
		float x = static_cast<float>(rand() % SCREEN_WIDTH);
		float y = static_cast<float>(rand() % SCREEN_HEIGHT);
		float radius = 15.0f + static_cast<float>(rand() % 10);
		balls.emplace_back(x, y, radius, &balls);
	}
}

void Game::exit() {
	if (window) {
		SDL_DestroyWindow(window);
	}
	SDL_Quit();
}

void Game::loop() {
	while (isRunning) {
		processInput();
		update();
		render();
	}
	exit();
}

bool Game::init(const char* title) {
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		SDL_Log("Fail to init");
		return false;
	}

	window = SDL_CreateWindow("MyGame", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
	if (!window) {
		SDL_Log("Fail to make window");
		return false;
	}

	renderer = SDL_CreateRenderer(window, NULL);
	if (!renderer) {
		SDL_Log("Fail to make renderer");
		return false;
	}

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	isRunning = true;

	populateBalls(20);

	return true;
}

void Game::processInput() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT) {
			isRunning = false;
		}
	}

	const bool* state = SDL_GetKeyboardState(NULL);
	if (state[SDL_SCANCODE_ESCAPE]) {
		isRunning = false;
	}
}

void Game::update() {
	// Update game objects
	float deltaTime = (SDL_GetTicks() - lastFrameTime) / 1000.0f;

	if(deltaTime > 0.05f) {
		deltaTime = 0.05f; //cap deltaTime to avoid big jumps
	}

	//update game logic here using deltaTime
	for(int i = 0; i < balls.size(); ++i) {
		balls[i].update(deltaTime);
	}
	
	//--

	lastFrameTime = SDL_GetTicks();
}

void Game::render() {
     // Render game objects
	SDL_SetRenderDrawColor(renderer,0,0,0,255);
	SDL_RenderClear(renderer);

	//Draw gameObjects here
	for(int i = 0; i < balls.size(); ++i) {
		balls[i].render(renderer);
	}

	//--

    SDL_RenderPresent(renderer);
}
