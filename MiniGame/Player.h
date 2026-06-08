#pragma once
#include "Position.h"
#include "Direction.h"
#include "Map.h"
#include "Projectile.h"

class Player
{
private:
	Position PlayerPosition;
public:
	Player();
	~Player();

	const Position& GetPosition() const;

	void Move(Direction InDirection, const Map& InMap);
	void Attack(Direction InDirection, vector<Projectile>& InProjectiles);

}; 



