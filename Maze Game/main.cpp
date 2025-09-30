#include <iostream>
#include <conio.h>
#include <unordered_set>
#include <string>

//#include "Labyrinth.h"
#include "Game.h"
using namespace std;

int main(int argc, char* argv[])
{
	int rows, columns, numberOfSpecials;
    if (argc != 4) {
        rows = 15;
        columns = 15;
        numberOfSpecials = 5;
    }

    else
    {
        rows = stoi(argv[1]);
        columns = stoi(argv[2]);
        numberOfSpecials = stoi(argv[3]);
    }


    srand(time(0));

	Game game = Game(rows, columns, numberOfSpecials);
    game.start();


    return 0;

}