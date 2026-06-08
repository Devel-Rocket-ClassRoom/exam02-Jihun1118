#pragma once
#include "Position.h"
#include "Direction.h"
class Monster
{
private:
	Position MonsterPosition;
	Direction MonsterMoveDirection;
	bool IsAlive;

public:
	Monster(const Position& InPosition, Direction InDirection);
	~Monster() = default;

	const Position& GetPosition() const;
	Direction GetDirection() const;
	bool GetIsAlive() const;

	void Move();
	void Die();
	
};

