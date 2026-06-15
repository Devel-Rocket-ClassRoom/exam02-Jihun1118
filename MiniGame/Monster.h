#pragma once
#include "Position.h"
#include "Direction.h"
#include <vector>

class Monster
{
private:
	Position MonsterPosition;
	Position NextPosition;
	bool IsAlive;
	bool CanMove = false;

public:
	Direction MonsterMoveDirection;

	Monster(const Position& InPosition, Direction InDirection);
	~Monster() = default;

	const Position& GetPosition() const;
	Direction GetDirection() const;
	bool GetIsAlive() const;

	void Move();
	void Die();
	
	//void TurnClockWise();
	//void TurnCounterClockWise();
	//void CalculateNextPosition();
};

