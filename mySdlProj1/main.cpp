#include "Game.h"

int main(int argc, char* argv[]) {
	Game g;
	bool success = g.init("My SDL3 Game");

	if (success) {
		g.loop();
	}

	g.exit();
	return 0;
}