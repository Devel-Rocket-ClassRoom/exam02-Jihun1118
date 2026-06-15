#include "Map.h"
#include <iostream>
Map::Map()
	: MapWidth(DefaultWidth),
	MapHeight(DefaultHeight),
	Tiles(new TilesType[DefaultWidth * DefaultHeight])
{
	InitializeTiles();
}


Map::~Map()
{
	delete[] Tiles;
	Tiles = nullptr;
}

int Map::GetWidth() const
{
	return MapWidth;
}

int Map::GetHeight() const
{
	return MapHeight;
}

void Map::InitializeTiles()
{
	for (int y = 0; y < MapHeight; y++)
	{
		for (int x = 0; x < MapWidth; x++)
		{
			if (y == 0 || y == MapHeight - 1 || x == 0 || x == MapWidth - 1)              //가장자리 벽 처리
			{
				Tiles[y * MapWidth + x] = TilesType::Wall;
			}
			else
			{
				Tiles[y * MapWidth + x] = TilesType::EmptyTiles;
			}
		}
	}
}

bool Map::IsValidPosition(const Position& Pos) const
{
	return	Pos.X >= 0 && Pos.X < MapWidth && Pos.Y >= 0 && Pos.Y < MapHeight;
}			// 유효한 범위면 true 반환


bool Map::IsWall(const Position& Pos) const
{
	return Tiles[Pos.Y * MapWidth + Pos.X] == TilesType::Wall;
}



void Map::PrintMap(const Position& InPlayerPosition, const std::vector<Monster>& InMonsters, const vector<Projectile>& InProjectiles) const
{
	for (int y = 0; y < MapHeight; y++)
	{
		for (int x = 0; x < MapWidth; x++)
		{
			//플레이어 출력
			if (x == InPlayerPosition.X && y == InPlayerPosition.Y)
			{
				printf("● ");
				continue;
			}

			bool HasProjectile = false;
			Direction ProjectileDirection = Direction::Up;

			//투사체 출력
			for (const Projectile& CurrentProjectile : InProjectiles)
			{
				const Position& ProjectilePosition =
					CurrentProjectile.GetPosition();

				if (CurrentProjectile.GetIsActive() &&
					x == ProjectilePosition.X &&
					y == ProjectilePosition.Y)
				{
					HasProjectile = true;
					ProjectileDirection =
						CurrentProjectile.GetDirection();

					break;
				}
			}
			if (HasProjectile)
			{
				if (ProjectileDirection == Direction::Left ||
					ProjectileDirection == Direction::Right)
				{
					printf("ㅡ");
				}
				else
				{
					printf("ㅣ");
				}

				continue;
			}

			bool HasMonster = false;
			Direction MonsterDirection = Direction::Up;
			// 몬스터 출력
			for (const Monster& CurrentMonster : InMonsters)
			{
				const Position& MonsterPosition = CurrentMonster.GetPosition();

				if (CurrentMonster.GetIsAlive() && x == MonsterPosition.X && y == MonsterPosition.Y)
				{
					HasMonster = true;
					MonsterDirection = CurrentMonster.GetDirection();
					break;
				}
			}

			if (HasMonster)
			{
				switch (MonsterDirection)
				{
				case Direction::Up:
					printf("▲ ");
					break;

				case Direction::Down:
					printf("▼ ");
					break;

				case Direction::Left:
					printf("◀ ");
					break;

				case Direction::Right:
					printf("▶ ");
					break;
				}
			}
			else if (Tiles[y * MapWidth + x] == TilesType::Wall)
			{
				printf("= ");
			}

			else
			{
				printf("· ");
			}
		}

		printf("\n");
	}
}
