#include "Labyrinth.h"
#include <cstdlib>
#include <ctime>
#include <unordered_set>
#include <array>
#include <chrono>
using namespace std;

namespace std {
    template<>
    struct hash<array<int, 2>> {
        size_t operator()(const array<int, 2>& arr) const {
            return hash<int>()(arr[0]) ^ (hash<int>()(arr[1]) << 1);
        }
    };
}

const vector<vector<char>> primer = {
    {'#', '#', 'U', '#', '#'},
    {'#', '.', 'R', '.', '#'},
    {'#', '.', '.', 'P', '#'},
    {'#', 'M', '.', '.', '#'},
    {'#', '#', '#', 'I', '#'}
};

const vector<vector<int>> spec = {
    {2, 3}
};

Labyrinth::Labyrinth() : entrance(2), exit(3), robot{ 1,2 }, minotaur{ 3, 1 }, rows(5), columns(5), maze(primer) {
}

array<int, 2> getRandomSetElement(unordered_set<array<int, 2>> set) {
    if (set.size() == 0) {
        return array<int, 2>{0,0};
    }
    int i = rand() % set.size();
    int j = 0;
    //cout << "perimeter" << '\n';
    for (auto it = set.begin(); it != set.end(); ++it) {
        //array<int, 2> a = *it;
        //cout << a[0] << ' ' << a[1] << '\n';
        if (i == j) {
            return *it;
        }
        j++;
    }
}

Labyrinth::Labyrinth(int n, int m, int numberOfSpecials)
{
	auto start = chrono::high_resolution_clock::now();

    vector<vector<char>> maze(n, vector<char>(m, '#'));

    int entrance = 1 + rand() % (m-1);
    maze[0][entrance] = 'R';
    
    unordered_set<array<int, 2>> visited;
    array<int, 2> entry = { 0,entrance };
    visited.insert(entry);

    unordered_set<array<int, 2>> perimeter;
    array<int, 2> firstSquare = { 1,entrance };
    perimeter.insert(firstSquare);

    array<int, 2> current = { 0, entrance };

    while (!perimeter.empty()) {
        array<int,2> next = getRandomSetElement(perimeter);
        perimeter.erase(next);
        int adjacentVisited = visited.count(array<int, 2>{next[0] + 1, next[1]})
            + visited.count(array<int, 2>{next[0] - 1, next[1]})
            + visited.count(array<int, 2>{next[0], next[1] + 1})
            + visited.count(array<int, 2>{next[0], next[1] - 1});

        if (next[0] == 0 || next[0] == n-1 || next[1] == 0 || next[1] == m - 1 || adjacentVisited > 1) {
            continue;
        }

        visited.insert(next);
        maze[next[0]][next[1]] = '.';
        perimeter.insert(array<int, 2>{next[0] + 1, next[1]});
        perimeter.insert(array<int, 2>{next[0] - 1, next[1]});
        perimeter.insert(array<int, 2>{next[0], next[1] + 1});
        perimeter.insert(array<int, 2>{next[0], next[1] - 1});

        current = next;
    }
    visited.erase(entry);

    array<int, 2> minotaur = getRandomSetElement(visited);
    maze[minotaur[0]][minotaur[1]] = 'M';
    visited.erase(minotaur);

    auto it = visited.begin();
    for (int i = 0; i < numberOfSpecials; i++) {
        array<int, 2> special = getRandomSetElement(visited);
        maze[special[0]][special[1]] = 'P';
        ++it;
    }

    maze[n - 1][current[1]] = 'I';

    this->rows = n;
    this->columns = m;
    this->maze = maze;
    this->exit = current[1];
    this->entrance = entrance;
    this->robot = array<int,2>{0,entrance};
    this->minotaur = minotaur;
	this->fogOfWar = FogOfWar();
	this->hammer = Hammer();
	this->sword = Sword();
	this->shield = Shield();

	auto end = chrono::high_resolution_clock::now();
	auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
	cout << "Labyrinth generated in " << duration.count() << " milliseconds.\n";
}



bool Labyrinth::moveRobot(char direction)
{
    int move[2] = { 0,0 };
    switch (direction) {
    case 72: move[0] = -1; break;
    case 80: move[0] = 1; break;
    case 75: move[1] = -1; break;
    case 77: move[1] = 1; break;
    default: cout << "Other special key: " << (int)direction << "\n"; break;
    }
    int x = this->robot[0];
    int y = this->robot[1];

    int new_x = x + move[0];
    int new_y = y + move[1];

	if (new_x < 0 || new_x >= this->rows || new_y < 0 || new_y >= this->columns) {
		return false; // Out of bounds
	}

    if (this->maze[new_x][new_y] == '#') {
        if (this->hammer.isActive()) {
			this->hammer.deactivate();
		}
        else{
            return false;
        }
    }

    else if(this->maze[new_x][new_y] == 'M'){
		if (this->sword.isActive()) {
			this->sword.deactivate();
			this->minotaur[0] = -1;
			this->minotaur[1] = -1;
		}
		else if (this->shield.isActive()) {
			this->shield.deactivate();
		}
		else {
            this->maze[x][y] = '.';
			this->maze[new_x][new_y] = 'M';
			this->robot[0] = -1;
			this->robot[1] = -1;
			return false;
		}
	}

    else if(this->maze[new_x][new_y] == 'P') {
        int i = rand() % 4;
        switch (i)
        {
        case 0:
            this->fogOfWar.activate();
            break;
		case 1:
			this->hammer.activate();
			break;
		case 2:
			this->sword.activate();
			break;
		case 3:
			this->shield.activate();
			break;
        default:
            break;
        }
    }

     this->maze[x][y] = '.';
     this->maze[new_x][new_y] = 'R';
     this->robot[0] = new_x;
     this->robot[1] = new_y;

     fogOfWar.decreaseMoves();
     hammer.decreaseMoves();
     sword.decreaseMoves();
     shield.decreaseMoves();

    return true;
}

void Labyrinth::moveMinotaur()
{
    if (this->minotaur[0] == -1 || this->minotaur[1] == -1) {
        return;
    }

    int distX = abs(this->robot[0] - this->minotaur[0]);
    int distY = abs(this->robot[1] - this->minotaur[1]);
    if (distX + distY == 1 && !shield.isActive() && !sword.isActive()) {
        this->maze[robot[0]][robot[1]] = 'M';
        this->maze[minotaur[0]][minotaur[1]] = '.';
        this->robot[0] = -1;
        this->robot[1] = -1;
        return;
    }

    vector<array<int, 2>> possibleMoves;
    if (this->minotaur[0] < this->rows - 1 && this->maze[this->minotaur[0] + 1][this->minotaur[1]] != '#') {
        possibleMoves.push_back(array<int,2>{1,0});
    }

    if (this->minotaur[1] < this->columns - 1 && this->maze[this->minotaur[0]][this->minotaur[1] + 1] != '#') {
        possibleMoves.push_back(array<int, 2>{0, 1});
    }

    if (this->minotaur[0] > 1 && this->maze[this->minotaur[0] - 1][this->minotaur[1]] != '#') {
        possibleMoves.push_back(array<int, 2>{-1, 0});
    }

    if (this->minotaur[1] > 1 && this->maze[this->minotaur[0]][this->minotaur[1] - 1] != '#') {
        possibleMoves.push_back(array<int, 2>{0, -1});
    }

    int moveNumber = rand() % possibleMoves.size();
    array<int, 2> move = possibleMoves[moveNumber];

    int x = this->minotaur[0];
    int y = this->minotaur[1];

    int new_x = x + move[0];
    int new_y = y + move[1];

    if (this->maze[new_x][new_y] == 'R' && sword.isActive()) {
		this->sword.deactivate();
		this->maze[new_x][new_y] = 'R';
		this->maze[x][y] = '.';
		this->minotaur[0] = -1;
		this->minotaur[1] = -1;
		return;
    }

	else if (this->maze[new_x][new_y] == 'R' && shield.isActive()) {
		this->shield.deactivate();
		this->maze[new_x][new_y] = 'R';
		this->maze[x][y] = 'M';
		return;
	}

    this->maze[x][y] = '.';
    this->maze[new_x][new_y] = 'M';
    this->minotaur[0] = new_x;
    this->minotaur[1] = new_y;
}

bool Labyrinth::isGameOver()
{
    if (this->robot[0] == -1) {
        return true;
    }

    if (this->robot[0] == this->rows - 1) {
        return true;
    }

    return false;
}


ostream& operator<<(ostream& os, const Labyrinth& labyrinth)
{
	system("cls");
	os << "FoW: " << labyrinth.fogOfWar.getMovesLeft() << " moves left\n";
	os << "Hammer: " << labyrinth.hammer.getMovesLeft() << " moves left\n";
	os << "Sword: " << labyrinth.sword.getMovesLeft() << " moves left\n";
	os << "Shield: " << labyrinth.shield.getMovesLeft() << " moves left\n";


    for (int i = 0; i < labyrinth.rows; i++) {
        for (int j = 0; j < labyrinth.columns; j++) {
			char cell = labyrinth.maze[i][j];
            if (labyrinth.fogOfWar.isActive()) {
                cell = ' ';
            }
            if (i > labyrinth.robot[0] - 2 && i < labyrinth.robot[0] + 2
                && (j > labyrinth.robot[1] - 2 && j < labyrinth.robot[1] + 2)) {
				cell = labyrinth.maze[i][j];
            }
            os << cell << " ";
        }
        os << '\n';
    }


    return os;
}


#include <fstream>

void Labyrinth::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open file " << filename << " for writing.\n";
        return;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            char cell = maze[i][j];
            if (fogOfWar.isActive()) {
                cell = ' ';
            }
            if (i > robot[0] - 2 && i < robot[0] + 2
                && (j > robot[1] - 2 && j < robot[1] + 2)) {
                cell = maze[i][j];
            }
            file << cell << " ";
        }
        file << '\n';
    }

    file.close();
    std::cout << "Labyrinth state saved to " << filename << '\n';
}
