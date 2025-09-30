#include <iostream>
#include <conio.h>
#include <unordered_set>
#include <string>
#include <ctime>
#include "Game.h"

void Game::start() {

    char direction;
    while (!labyrinth.isGameOver()) {

        cout << labyrinth;

        char direction = _getch();

        if (direction == 27) {
            break;
        }

        if (direction == -32 || direction == 0) {
            direction = _getch();
            if (!labyrinth.moveRobot(direction)) {
                cout << '\n';
                continue;
            }
            labyrinth.moveMinotaur();

        }
        cout << '\n';
    }
    stop();
}


void Game::stop() {
    cout << labyrinth;
	active = false;
	cout << "Game Over! Thanks for playing!\n";
	labyrinth.saveToFile("labyrinth.txt");
}