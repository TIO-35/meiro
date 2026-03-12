#pragma once
#include <vector>
#include <queue>

struct Pos
{
	int x, y;
};

enum TailType
{
	WALL,
	ROAD,
	ROOT,
	START,
	GOAL,
	PATH
};
struct Size
{
	int width;
	int height;
};

enum SearchAlgo
{
	SEARCH_BFS,
	SEARCH_DIK,
};

struct Tile
{
	TailType type;
	int Number;
	Pos parent;
	int Range;
	int WalkedOrder;
	bool Stop = false;
};

struct Place
{
	int x, y;
	int cost;
};


struct CheckPlace
{
	bool operator()(const Place& a, const Place& b) const
	{
		return a.cost > b.cost;  
	}
};

class Maze
{
public:
	Maze(int w, int h);

	void GenerateDig();
	void Regenerate();

	void InitSearch(SearchAlgo algo);
	bool StepSearch();

	bool Searching() const { return Searching_; }
	bool GoalFound() const { return goalFound_; }
	Pos FindRoadTail();
	bool Inside(int x, int y) const;
	int GetWidth() const { return w; }
	int GetHeight() const { return h; }
	const Tile& GetTile(int x, int y) const { return cells_[y][x]; }

private:
	bool IsWall(int x, int y) const;
	int w, h;
	std::vector<std::vector<Tile>> cells_;

	bool Searching_;
	bool goalFound_;
	int WalkedCounter_;
	std::queue<Place> Queue_;
	std::priority_queue<Place, std::vector<Place>, CheckPlace> q_;
	SearchAlgo currentAlgo_;
	Size size = { 25,25 };

	int start_x, start_y;
	int goal_x, goal_y;
};


