#include "Player.h"
Player::Player()
	: PlayerPosition{ 5, 5 }
{
}

Player::~Player()
{
}

const Position& Player::GetPosition() const
{
	return PlayerPosition;
}



void Player::Move(Direction InDirection, const Map& InMap)
{
	Position NextPosition = PlayerPosition;
	switch (InDirection) 
	{
	case Direction::Up:
		NextPosition.Y--;
		break;
	
	case Direction::Down:
		NextPosition.Y++;
		break;
	
	case Direction::Left:
		NextPosition.X--;
		break;

	case Direction::Right:
		NextPosition.X++;
		break;
	}

	if (!InMap.IsWall(NextPosition))
	{
		PlayerPosition = NextPosition;
	}

}

void Player::Attack(Direction InDirection, vector<Projectile>& InProjectiles)
{
	InProjectiles.emplace_back(PlayerPosition, InDirection);
}
