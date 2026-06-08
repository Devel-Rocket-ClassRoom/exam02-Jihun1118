#include "Monster.h"

Monster::Monster(const Position& InPosition, Direction InDirection)
	: MonsterPosition(InPosition),
	  MonsterMoveDirection(InDirection),
	  IsAlive(true)
{
}


const Position& Monster::GetPosition() const
{
	return MonsterPosition;
}

Direction Monster::GetDirection() const
{
	return MonsterMoveDirection;
}

bool Monster::GetIsAlive() const
{
	return IsAlive;
}

void Monster::Move()
{
	if (!IsAlive)
	{
		return;
	}

	switch (MonsterMoveDirection)
	{
	case Direction::Up:
		MonsterPosition.Y--;
		break;

	case Direction::Down:
		MonsterPosition.Y++;
		break;

	case Direction::Left:
		MonsterPosition.X--;
		break;

	case Direction::Right:
		MonsterPosition.X++;
		break;
	}
}


void Monster::Die()
{
	IsAlive = false;
}
