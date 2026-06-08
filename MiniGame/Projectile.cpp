#include "Projectile.h"

Projectile::Projectile(const Position& InPosition, Direction InDirection)
    : ProjectilePosition(InPosition),
      MoveDirection(InDirection),
      IsActive(true)
{
}
//void Projectile::Activate( const Position& InStartPosition, Direction InDirection)
//{
//
//    if (IsActive)
//    {
//        return;
//    }
//
//    ProjectilePosition = InStartPosition;
//    MoveDirection = InDirection;
//    IsActive = true;
//}

void Projectile::Move()
{
    if (!IsActive)
    {
        return;
    }

    switch (MoveDirection)
    {
    case Direction::Up:
        ProjectilePosition.Y--;
        break;

    case Direction::Down:
        ProjectilePosition.Y++;
        break;

    case Direction::Left:
        ProjectilePosition.X--;
        break;

    case Direction::Right:
        ProjectilePosition.X++;
        break;
    }
}

void Projectile::Deactivate()
{
    IsActive = false;
}


const Position& Projectile::GetPosition() const
{
    return ProjectilePosition;
}

Direction Projectile::GetDirection() const
{
    return MoveDirection;
}

bool Projectile::GetIsActive() const
{
    return IsActive;
}