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
	int TurnCount = 0;
	bool IsRunning = true;



public:
	Game();
	void Run();
	void Update();
	void ProcessInput();
	void Render();
	void SpawnMonster();
	void UpdateProjectiles();
	void CheckProjectileMonsterCollision();

	bool CheckPlayerMonsterCollision(const Position& PreviousPlayerPosition, const vector<Position>& PreviousMonsterPositions ) const;
	bool CheckMonsterReachedWall() const;

 
};

