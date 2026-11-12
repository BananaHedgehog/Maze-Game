/*
	GPF Week 6 - Maze Start Code
*/

#include <iostream>
#include <vector>
#include <time.h>
#include <stdio.h>

#include "Framework.h"
using namespace std;

struct Vector2 
{
	int x = 0;
	int y = 0;
};


// Screen dimensions
int gScreenWidth{ 800 };
int gScreenHeight{ 600 };

// Delay to slow things down
int gTimeDelayMS{ 100 };

// Maze size as constants
constexpr int kMazeColumnsX{ 20 };
constexpr int kMazeRowsY{ 20 };

const int numOfFirePits = 3;

/*
	2 Dimensional Arrays
	You can think of these as being an array of arrays

	The maze has kMazeColumnsX columns across (20 by default) represented by an array
	We then have kMazeRowsY (20) of these arrays, one for each row

	Columns and rows can be confusing so we tend to prefer working with x and y
	x is the horizontal axis (columns) across and y is the vertical axis (rows) down.

	Each single item is called a cell.

	E.g. to output the value of the cell at 16 X (column 16) and 1 Y (row 1) we would write:
	cout << map[1][16] << endl; // outputs G
*/

char map[kMazeRowsY][kMazeColumnsX] = {
	// 20 columns (x axis) by 20 rows (y axis)
	// X0   X1   X2   X3   X4   X5   X6   X7   X8   X9   X10  X11  X12  X13  X14  X15  X16  X17  X18  X19 
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },	//Y0
	{ 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W' },	//Y1
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W' },	//Y2
	{ 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W', '.', 'W', 'W', '.', 'W', 'K', '.', '.', '.', 'W' },	//Y3
	{ 'W', '.', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W' },	//Y4
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', '.', '.', '.', 'W' },	//Y5
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', '.', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', '.', '.', 'W' },	//Y6
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W' },	//Y7
	{ 'W', '.', '.', 'K', '.', '.', '.', '.', 'P', '.', 'W', '.', '.', '.', 'W', '.', '.', '.', '.', 'W' },	//Y8
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W', 'W' },	//Y9
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W' },	//Y10
	{ 'W', '.', 'C', '.', 'G', 'W', '.', '.', '.', 'W', 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W' },	//Y11
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', '.', '.', '.', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W' },	//Y12
	{ 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W', 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', 'W' },	//Y13
	{ 'W', '.', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', '.', 'W', '.', 'W', 'C', 'W', 'W', 'W', 'W' },	//Y14
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', 'W', '.', '.', '.', 'W', 'W' },	//Y15
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', '.', 'W', 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W' },	//Y16
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W', '.', '.', 'W', 'W', 'W', '.', 'W', 'W', '.', 'W' },	//Y17
	{ 'W', '.', '.', '.', '.', '.', '.', '.', '.', 'W', '.', '.', '.', '.', '.', '.', '.', '.', '.', 'W' },	//Y18
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },	//Y19
};

struct Key
{
	Vector2 position;
	Vector2 doorToOpen;

	void OpenDoor()
	{
		map[doorToOpen.y][doorToOpen.x] = 'O';
	}
};

void DrawMaze();
Vector2 FindPlayer();
Vector2 FindGoal();
bool CanMoveThere(int, int, char(&inputMap)[kMazeRowsY][kMazeColumnsX]);
Vector2 RandomPosition();
void AIMove();
int RandomAvailableDirection(bool[4]);
Vector2 FindChar(char);
vector<Vector2> FindAll(char);

void ResetAICellsMap(bool(&visitedCells)[kMazeRowsY][kMazeColumnsX])
{
	for (size_t y = 0; y < kMazeRowsY; y++)
	{
		for (size_t x = 0; x < kMazeColumnsX; x++)
		{
			visitedCells[y][x] = false;
		}
	}
}

void ResetAIMap();

Vector2 cellSize = { gScreenWidth / kMazeColumnsX , gScreenHeight / kMazeRowsY };

Vector2 firePits[numOfFirePits];

bool hasKey = false;

//ai
Vector2 aiPos;
bool aiCanMoveThere[4];
int aiLastMoveDir;
bool hasVisitedCell[kMazeRowsY][kMazeColumnsX];
char aiMap[kMazeRowsY][kMazeColumnsX]; //ai map works with no player

int main()
{
	srand(time(0));
	for (size_t y = 0; y < kMazeRowsY; y++)
	{
		for (size_t x = 0;  x < kMazeColumnsX;  x++)
		{
			aiMap[y][x] = map[y][x];
		}
	}
	//random player and goal position
	Vector2 playerPos = FindPlayer();
	map[playerPos.y][playerPos.x] = 'P';

	Vector2 goalPos = FindGoal();
	map[goalPos.y][goalPos.x] = 'G';

	vector<Key> keys;
	vector<Vector2> foundKeys = FindAll('K');
	for (size_t i = 0; i < foundKeys.size(); i++)
	{
		Key newKey;
		newKey.position = foundKeys[i];
		keys.push_back(newKey);
	}

	keys[0].doorToOpen = Vector2{ 2, 11 };
	keys[1].doorToOpen = Vector2{ 15, 14 };

	//aiPos = RandomPosition();
	//map[aiPos.y][aiPos.x] = 'A';

	//for (size_t i = 0; i < numOfFirePits; i++)
	//{
	//	firePits[i] = RandomPosition();
	//	map[firePits[i].y][firePits[i].x] = 'F';
	//}

	StartClock();
	while (UpdateFramework())
	{
		//get input and processes movement
		switch (GetLastKeyPressed())
		{
		case EKeyPressed::eNone:
			break;
		case EKeyPressed::eUp:
			if (CanMoveThere(playerPos.x, playerPos.y - 1, map))
			{
				map[playerPos.y][playerPos.x] = '.';
				playerPos.y -= 1;
				map[playerPos.y][playerPos.x] = 'P';
			}
			break;
		case EKeyPressed::eDown:
			if (CanMoveThere(playerPos.x, playerPos.y + 1, map))
			{
				map[playerPos.y][playerPos.x] = '.';
				playerPos.y += 1;
				map[playerPos.y][playerPos.x] = 'P';
			}
			break;
		case EKeyPressed::eLeft:
			if (CanMoveThere(playerPos.x - 1, playerPos.y, map))
			{
				map[playerPos.y][playerPos.x] = '.';
				playerPos.x -= 1;
				map[playerPos.y][playerPos.x] = 'P';
			}
			break;
		case EKeyPressed::eRight:
			if (CanMoveThere(playerPos.x + 1, playerPos.y, map))
			{
				map[playerPos.y][playerPos.x] = '.';
				playerPos.x += 1;
				map[playerPos.y][playerPos.x] = 'P';
			}
			break;
		default:
			break;
		}

		//checks if player is at goal
		if (playerPos.x == goalPos.x && playerPos.y == goalPos.y)
		{
			//win
			cout << "You reached the goal in " << GetElapsedTime() << " seconds. Well done!" << endl;
			StartClock();
			//moves goal to new random position
			goalPos = RandomPosition();
			map[goalPos.y][goalPos.x] = 'G';
			break;
			//ResetAICellsMap(hasVisitedCell);
			//ResetAIMap();
		}

		for (size_t i = 0; i < keys.size(); i++)
		{
			if (playerPos.x == keys[i].position.x && playerPos.y == keys[i].position.y)
			{
				cout << "picked up key\n";
				keys[i].OpenDoor();
				keys.erase(keys.begin() + i);
			}
		}
		 
		
		//AIMove();
		//if (aiPos.x == goalPos.x && aiPos.y == goalPos.y)
		//{
		//	cout << "The AI reached the goal in " << GetElapsedTime() << " seconds." << endl;
		//	StartClock();
		//	//moves goal to new random position
		//	goalPos = RandomPosition();
		//	map[goalPos.y][goalPos.x] = 'G';
		//	ResetAICellsMap(hasVisitedCell);
		//	ResetAIMap();
		//}

		DrawMaze();
	}

	return 0;
}

void DrawMaze()
{
	for (size_t y = 0; y < kMazeRowsY; y++)
	{
		for (size_t x = 0; x < kMazeColumnsX; x++)
		{
			switch (map[y][x])
			{
			case 'W':
				ChangeColour(0, 0, 0, 255);
				break;
			case '.':
				ChangeColour(255, 255, 255, 255);
				break;
			case 'P':
				ChangeColour(0, 0, 255, 255);
				break;
			case 'G':
				ChangeColour(0, 255, 0, 255);
				break;
			case 'A':
				ChangeColour(255, 0, 255, 255);
				break;
			case 'F':
				ChangeColour(255, 0, 0, 255);
				break;
			case 'O':
				ChangeColour(255, 255, 255, 255);
				break;
			case 'C':
				ChangeColour(127, 127, 127, 255);
				break;
			case 'K':
				ChangeColour(255, 255, 0, 255);
				break;
			default:
				break;
			}

			DrawRectangle(x * cellSize.x, y * cellSize.y, cellSize.x, cellSize.y);
		}
	}
}

Vector2 FindPlayer()
{
	for (int y = 0; y < kMazeRowsY; y++)
	{
		for (int x = 0; x < kMazeColumnsX; x++)
		{
			if (map[y][x] == 'P')
			{
				return Vector2{ x, y };
			}
		}
	}
}

Vector2 FindGoal()
{
	for (int y = 0; y < kMazeRowsY; y++)
	{
		for (int x = 0; x < kMazeColumnsX; x++)
		{
			if (map[y][x] == 'G')
			{
				return Vector2{ x, y };
			}
		}
	}
}

Vector2 FindChar(char toFind)
{
	for (int y = 0; y < kMazeRowsY; y++)
	{
		for (int x = 0; x < kMazeColumnsX; x++)
		{
			if (map[y][x] == toFind)
			{
				//cout << x << y << endl;
				return Vector2{ x, y };
			}
		}
	}
}

vector<Vector2> FindAll(char toFind)
{
	vector<Vector2> found;
	for (int y = 0; y < kMazeRowsY; y++)
	{
		for (int x = 0; x < kMazeColumnsX; x++)
		{
			if (map[y][x] == toFind)
			{
				found.push_back(Vector2{ x, y });
			}
		}
	}
	return found;
}

bool CanMoveThere(int x, int y, char(&inputMap)[kMazeRowsY][kMazeColumnsX])
{
	if (inputMap[y][x] == 'W' || inputMap[y][x] == 'P' || inputMap[y][x] == 'A' || inputMap[y][x] == 'C')
	{
		return false;
	}
	return true;
}

Vector2 RandomPosition()
{
	Vector2 newPos;
	newPos.x = rand() % kMazeColumnsX;
	newPos.y = rand() % kMazeRowsY;
	if (map[newPos.y][newPos.x] == '.')
	{
		return newPos;
	}
	else
	{
		RandomPosition();
	}
}

void AIMove()
{
	bool surroundingCells[4];
	surroundingCells[0] = hasVisitedCell[aiPos.y - 1][aiPos.x];
	surroundingCells[1] = hasVisitedCell[aiPos.y + 1][aiPos.x];
	surroundingCells[2] = hasVisitedCell[aiPos.y][aiPos.x - 1];
	surroundingCells[3] = hasVisitedCell[aiPos.y][aiPos.x + 1];

	bool replaceWithWall = false;

	int availableDirections = 0;

	for (size_t i = 0; i < 4; i++)
	{
		aiCanMoveThere[i] = false;
	}

	if (CanMoveThere(aiPos.x, aiPos.y - 1, aiMap))
	{
		//up
		aiCanMoveThere[0] = true;
		availableDirections++;
	}
	if (CanMoveThere(aiPos.x, aiPos.y + 1, aiMap))
	{
		//down
		aiCanMoveThere[1] = true;
		availableDirections++;
	}
	if (CanMoveThere(aiPos.x - 1, aiPos.y, aiMap))
	{
		//left
		aiCanMoveThere[2] = true;
		availableDirections++;
	}
	if (CanMoveThere(aiPos.x + 1, aiPos.y, aiMap))
	{
		//right
		aiCanMoveThere[3] = true;
		availableDirections++;
	}
	//check what cells can be moved to
	//check if all cells are true or false -> random direction move
	//else random move between cells that are false

	int allTrue = 0;
	int allFalse = 0;
	for (size_t i = 0; i < 4; i++)
	{
		if (aiCanMoveThere[i])
		{
			if (surroundingCells[i])
			{
				allTrue++;
			}
			else
			{
				allFalse++;
			}
		}
	}

	if (allTrue == availableDirections || allFalse == availableDirections)
	{
		//move in random available direction
	}
	else
	{
		//randomly pick between false directions
		for (size_t i = 0; i < 4; i++)
		{
			if (aiCanMoveThere[i])
			{
				if (surroundingCells[i])
				{
					aiCanMoveThere[i] = false;
				}
			}
		}
	}
	if (availableDirections == 1)
	{
		replaceWithWall = true; //having a player probably breaks this logic
	}

	aiCanMoveThere[aiLastMoveDir] = false;

	bool aiCanMove = false;
	for (size_t i = 0; i < 4; i++)
	{
		if (aiCanMoveThere[i])
		{
			aiCanMove = true;
		}
	}
	
	if (!aiCanMove)
	{
		switch (aiLastMoveDir)
		{
		case 0:
			if (CanMoveThere(aiPos.x, aiPos.y - 1, aiMap))
			{
				aiCanMoveThere[aiLastMoveDir] = true;
			}
			else
			{
				return;
			}
			break;
		case 1:
			if (CanMoveThere(aiPos.x, aiPos.y + 1, aiMap))
			{
				aiCanMoveThere[aiLastMoveDir] = true;
			}
			else
			{
				return;
			}
			break;
		case 2:
			if (CanMoveThere(aiPos.x - 1, aiPos.y, aiMap))
			{
				aiCanMoveThere[aiLastMoveDir] = true;
			}
			else
			{
				return;
			}
			break;
		case 3:
			if (CanMoveThere(aiPos.x + 1, aiPos.y, aiMap))
			{
				aiCanMoveThere[aiLastMoveDir] = true;
			}
			else
			{
				return;
			}
			break;
		default:
			break;
		}
	}

	int moveDir = RandomAvailableDirection(aiCanMoveThere);
	switch (moveDir)
	{
	case 0:
		map[aiPos.y][aiPos.x] = '.';
		aiMap[aiPos.y][aiPos.x] = replaceWithWall ? 'W' : '.';
		hasVisitedCell[aiPos.y][aiPos.x] = true;
		aiPos.y -= 1;
		map[aiPos.y][aiPos.x] = 'A';
		aiMap[aiPos.y][aiPos.x] = 'A';
		
		break;
	case 1:
		map[aiPos.y][aiPos.x] = '.';
		aiMap[aiPos.y][aiPos.x] = replaceWithWall ? 'W' : '.';
		hasVisitedCell[aiPos.y][aiPos.x] = true;
		aiPos.y += 1;
		map[aiPos.y][aiPos.x] = 'A';
		aiMap[aiPos.y][aiPos.x] = 'A';

		break;
	case 2:
		map[aiPos.y][aiPos.x] = '.';
		aiMap[aiPos.y][aiPos.x] = replaceWithWall ? 'W' : '.';
		hasVisitedCell[aiPos.y][aiPos.x] = true;
		aiPos.x -= 1;
		map[aiPos.y][aiPos.x] = 'A';
		aiMap[aiPos.y][aiPos.x] = 'A';

		break;
	case 3:
		map[aiPos.y][aiPos.x] = '.';
		aiMap[aiPos.y][aiPos.x] = replaceWithWall ? 'W' : '.';
		hasVisitedCell[aiPos.y][aiPos.x] = true;
		aiPos.x += 1;
		map[aiPos.y][aiPos.x] = 'A';
		aiMap[aiPos.y][aiPos.x] = 'A';

		break;
	default:
		break;
	}

	if (moveDir % 2 == 0)
	{
		aiLastMoveDir = moveDir + 1;
	}
	else
	{
		aiLastMoveDir = moveDir - 1;
	}
}

int RandomAvailableDirection(bool availableDirections[4])
{
	int randDir = rand() % 4;
	if (availableDirections[randDir])
	{
		return randDir;
	}
	else
	{
		RandomAvailableDirection(availableDirections);
	}
}

void ResetAIMap()
{
	for (size_t y = 0; y < kMazeRowsY; y++)
	{
		for (size_t x = 0; x < kMazeColumnsX; x++)
		{
			aiMap[y][x] = map[y][x];
		}
	}
}