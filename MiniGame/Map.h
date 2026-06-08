#include "Position.h"
#include "vector"
#include "Monster.h"
#include "Projectile.h"
using namespace std;
#pragma once
enum class TilesType
{
	OutSide = -1,		// 맵 내부가 아님
	EmptyTiles = 0,		// 빈 타일
	Wall,				// 벽 타일 
};

class Map
{
private:
	static constexpr int DefaultWidth = 10;
	static constexpr int DefaultHeight = 10;

	int MapWidth = 0;
	int MapHeight = 0;
	TilesType* Tiles = nullptr;
public:
	Map();
	~Map();

	int GetWidth() const;
	int GetHeight() const;
	void InitializeTiles();
	bool IsValidPosition(const Position& InPosition) const;
	bool IsWall(const Position& InPosition) const;
	void PrintMap(const Position& InPlayerPosition,const vector<Monster>& InMonsters , const vector<Projectile>& InProjectiles) const;
};

