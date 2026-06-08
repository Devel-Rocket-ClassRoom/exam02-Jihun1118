#pragma once

#include "Position.h"
#include "Direction.h"

class Projectile
{
private:
    Position ProjectilePosition{ 0, 0 };
    Direction MoveDirection = Direction::Up;
    bool IsActive = false;

public:
    Projectile(const Position& InPosition,Direction InDirection);
    Projectile() = default;
    ~Projectile() = default;

    //void Activate(const Position& InStartPosition, Direction InDirection);

    const Position& GetPosition() const;
    Direction GetDirection() const;
    bool GetIsActive() const;

    void Move();
    void Deactivate();

};