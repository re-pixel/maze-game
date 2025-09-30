#pragma once
#include <iostream>
#include <vector>
#include <array>
#include "SpecialItem.h"

using namespace std;
class Labyrinth
{
private:
	int exit;
	int entrance;
	int rows;
	int columns;
	Hammer hammer;
	Sword sword;
	Shield shield;
	FogOfWar fogOfWar;
	array<int, 2> robot;
	array<int, 2> minotaur;
	vector<vector<char>> maze;

public:
	Labyrinth();
	Labyrinth(int n, int m, int numberOfSpecials);
	~Labyrinth() = default;

	bool moveRobot(char direction);
	void moveMinotaur();
	bool isGameOver();
	void saveToFile(const string& filename) const;

	friend ostream& operator<<(ostream& os, const Labyrinth& labyrinth);
};

