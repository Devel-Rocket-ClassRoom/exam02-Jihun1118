#include <iostream>
#include "Map.h"
#include "Player.h"
#include "Game.h"
#include <time.h>
int main()
{/*
    Map GameMap;
    Player GamePlayer;

    GameMap.PrintMap(GamePlayer.GetPosition());*/
    
    unsigned int Seed = (unsigned int)time(0);
    srand(Seed);
    Game game1;
    game1.Run();
}