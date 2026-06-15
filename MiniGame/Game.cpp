#include <string>
#include <conio.h>
#include <Windows.h>
#include <iostream>
#include "Map.h"
#include "Game.h"
using namespace std;

Game::Game()
{

}

void Game::Run()
{
	while (true)
	{
		Reset();

		while (IsRunning)
		{
			system("cls");
			Render();
			Update();
		}

		system("cls");
		HighScoreRenwal();
		Render();
		printf("게임 오버\n");
		printf("다시 하려면 스페이스바를 누르세요. 다른 키 입력 시 종료됩니다.\n");
		if (_getch() == ' ')
		{
			continue;
		}
		else
			return;
	}
}

void Game::Update()
{
	Position PreviousPlayerPosition = GamePlayer.GetPosition();
	vector<Position> PreviousMonsterPositions;

	for (const Monster& CurrentMonster : Monsters)
	{
		PreviousMonsterPositions.push_back(CurrentMonster.GetPosition());
	}

	ProcessInput();

	if (!IsRunning)
	{
		return;
	}
	UpdateProjecTiles();
	CheckProjectileMonsterCollision();
	if (TurnCount % 2 == 0)
	{
		for (Monster& CurrentMonster : Monsters)
		{
			CurrentMonster.Move();
		}
	}
	CheckProjectileMonsterCollision();

	if (CheckPlayerMonsterCollision(PreviousPlayerPosition, PreviousMonsterPositions))
	{
		IsRunning = false;
		return;
	}

	if (CheckMonsterReachedWall())
	{
		IsRunning = false;
	}

	TurnCount++;
	if (TurnCount == 1 || TurnCount % 3 == 1)
	{
		SpawnMonster();
	}
}


void Game::Render()
{
	GameMap.PrintMap(GamePlayer.GetPosition(), Monsters, Projectiles);
	PrintScore();
}

void Game::SpawnMonster()
{
	Position SpawnPosition;
	Direction SpawnDirection;

	int SpawnSide = rand() % 4;
	switch (SpawnSide)
	{
	case 0:		// 위쪽 벽
		SpawnPosition.X = rand() % (GameMap.GetWidth() - 2) + 1;        // 0부터 14까진데 0부터 12까지로 하고, 1늘리면 1부터 13까지니까 0과 14제외됨 -> 모서리에서 생성되는 것 제외
		SpawnPosition.Y = 0;
		SpawnDirection = Direction::Down;
		break;
	case 1:		// 아래쪽 벽
		SpawnPosition.X = rand() % (GameMap.GetWidth() - 2) + 1;
		SpawnPosition.Y = GameMap.GetHeight() - 1;
		SpawnDirection = Direction::Up;
		break;

	case 2:		// 왼쪽 벽
		SpawnPosition.X = 0;
		SpawnPosition.Y = rand() % (GameMap.GetWidth() - 2) + 1;
		SpawnDirection = Direction::Right;
		break;

	case 3:		// 오른쪽 벽
		SpawnPosition.X = GameMap.GetWidth() - 1;
		SpawnPosition.Y = rand() % (GameMap.GetWidth() - 2) + 1;
		SpawnDirection = Direction::Left;
		break;
	}
	Monsters.emplace_back(SpawnPosition, SpawnDirection);
}

void Game::UpdateProjecTiles()
{
	for (Projectile& CurrentProjectile : Projectiles)
	{
		if (!CurrentProjectile.GetIsActive())
		{
			continue;
		}

		CurrentProjectile.Move();

		const Position& ProjectilePosition =
			CurrentProjectile.GetPosition();

		if (!GameMap.IsValidPosition(ProjectilePosition) ||
			GameMap.IsWall(ProjectilePosition))
		{
			CurrentProjectile.Deactivate();
		}
	}
}


void Game::CheckProjectileMonsterCollision()
{
	for (Projectile& CurrentProjectile : Projectiles)
	{
		if (!CurrentProjectile.GetIsActive())
		{
			continue;
		}

		const Position& ProjectilePosition =
			CurrentProjectile.GetPosition();

		for (Monster& CurrentMonster : Monsters)
		{
			if (!CurrentMonster.GetIsAlive())
			{
				continue;
			}

			const Position& MonsterPosition =
				CurrentMonster.GetPosition();

			if (ProjectilePosition.X == MonsterPosition.X &&
				ProjectilePosition.Y == MonsterPosition.Y)
			{
				CurrentMonster.Die();
				CurrentProjectile.Deactivate();
				KillCount++;
				break;
			}
		}
	}
}

void Game::PrintScore()
{
	printf("처치한 몬스터 수 : [%d] \n", KillCount);
	printf("최고 기록 : [%d]\n", HighScore);
}

void Game::Reset()
{
	IsRunning = true;
	KillCount = 0;
	TurnCount = 0;
	Monsters.clear();
	Projectiles.clear();

}

void Game::HighScoreRenwal()
{
	if (HighScore < KillCount)
	{
		HighScore = KillCount;
	}
}




bool Game::CheckPlayerMonsterCollision(const Position& PreviousPlayerPosition, const std::vector<Position>& PreviousMonsterPositions) const
{
	const Position& CurrentPlayerPosition = GamePlayer.GetPosition();

	for (size_t i = 0; i < Monsters.size(); i++)
	{
		if (!Monsters[i].GetIsAlive())
		{
			continue;
		}

		const Position& CurrentMonsterPosition = Monsters[i].GetPosition();

		const Position& PreviousMonsterPosition = PreviousMonsterPositions[i];

		bool IsSamePosition =
			CurrentPlayerPosition.X == CurrentMonsterPosition.X &&
			CurrentPlayerPosition.Y == CurrentMonsterPosition.Y;

		bool IsCrossCollision =
			CurrentPlayerPosition.X == PreviousMonsterPosition.X &&
			CurrentPlayerPosition.Y == PreviousMonsterPosition.Y &&
			CurrentMonsterPosition.X == PreviousPlayerPosition.X &&
			CurrentMonsterPosition.Y == PreviousPlayerPosition.Y;

		if (IsSamePosition || IsCrossCollision)
		{
			return true;
		}
	}
	return false;
}

bool Game::CheckMonsterReachedWall() const
{
	for (const Monster& CurrentMonster : Monsters)
	{

		if (!CurrentMonster.GetIsAlive())
		{
			continue;
		}

		const Position& MonsterPosition =
			CurrentMonster.GetPosition();

		switch (CurrentMonster.GetDirection())
		{
		case Direction::Up:
			if (MonsterPosition.Y < 0)
			{
				return true;
			}
			break;

		case Direction::Down:
			if (MonsterPosition.Y >= GameMap.GetHeight())
			{
				return true;
			}
			break;

		case Direction::Left:
			if (MonsterPosition.X < 0)
			{
				return true;
			}
			break;

		case Direction::Right:
			if (MonsterPosition.X >= GameMap.GetWidth())
			{
				return true;
			}
			break;
		}
	}

	return false;
}


void Game::ProcessInput()
{
	while (true)
	{
		int Key = _getch();

		// Space 자체가 먼저 입력되면 방향키를 계속 기다린다.
		if (Key == ' ')
		{
			continue;
		}

		// 방향키가 아니면 잘못된 입력이므로 다시 입력받는다.
		if (Key != 0 && Key != 224)
		{
			continue;
		}

		int ArrowKey = _getch();
		Direction InputDirection;

		switch (ArrowKey)
		{
		case 72:
			InputDirection = Direction::Up;
			break;

		case 80:
			InputDirection = Direction::Down;
			break;

		case 75:
			InputDirection = Direction::Left;
			break;

		case 77:
			InputDirection = Direction::Right;
			break;

		default:
			continue;
		}

		bool IsSpacePressed = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;

		if (IsSpacePressed)
		{
			GamePlayer.Attack(InputDirection, Projectiles);
		}
		else
		{
			GamePlayer.Move(InputDirection, GameMap);
		}

		// 이동이나 공격이 정상적으로 실행된 경우에만 입력 종료
		return;
	}
}