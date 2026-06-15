#pragma once
#include "Map.h"
#include "Player.h"
#include "Monster.h"
#include "vector"
#include "Projectile.h"
using namespace std;

class Game
{
private:
		
	Map GameMap;
	Player GamePlayer;
	vector<Monster> Monsters;
	vector<Projectile> Projectiles;

	int KillCount = 0;
	int TurnCount = 0;
	bool IsRunning = true;
	int HighScore = 0;


public:
	Game();
	void Run();
	void Update();
	void ProcessInput();
	void Render();
	void SpawnMonster();
	void UpdateProjecTiles();
	void CheckProjectileMonsterCollision();
	void PrintScore();
	void Reset();
	void HighScoreRenwal();

	bool CheckPlayerMonsterCollision(const Position& PreviousPlayerPosition, const vector<Position>& PreviousMonsterPositions ) const;
	bool CheckMonsterReachedWall() const;

 
};

