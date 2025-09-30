#pragma once
#include "Labyrinth.h"

class Game {
	bool active;
	Labyrinth labyrinth;
public:
	Game() : active(true) {}
	Game(int n, int m, int numberOfSpecials)
		: active(true), labyrinth(n, m, numberOfSpecials) {}

	void start();
	void stop();

	bool isActive() const {
		return active;
	}
};