#include <stdio.h>
#include <stdlib.h>
#define NORD 0
#define EST 1
#define SUD 2
#define OUEST 3


struct map
{
    int **grid;
    int width;
    int length;
    int **modifiers;
    int distance;
};

typedef struct map map;

struct coordinate
{
    int x;
    int y;
};

typedef struct coordinate coordinate;

coordinate get_global_coordinate(coordinate coord, map *gameMap)
{
    coordinate globalCoord;
    globalCoord.x = coord.x;
    globalCoord.y = coord.y + gameMap->distance;
    return globalCoord;
}

coordinate get_local_coordinate(coordinate coord, map *gameMap)
{
    coordinate localCoord;
    localCoord.x = coord.x;
    localCoord.y = coord.y - gameMap->distance;
    return localCoord;
}

int main()
{
    map gameMap;

    gameMap.grid = NULL;
    gameMap.width = 10;
    gameMap.length = 50;
    gameMap.distance = 0;
    gameMap.modifiers = NULL;
    gameMap.grid = malloc(sizeof(int *) * gameMap.length);
    gameMap.modifiers = malloc(sizeof(int *) * gameMap.length);
    for (int i = 0; i < gameMap.length; i++)
    {
        gameMap.grid[i] = malloc(sizeof(int) * gameMap.width);
        gameMap.modifiers[i] = malloc(sizeof(int) * gameMap.width);
    }
    for (int i = 0; i < gameMap.length; i++)
    {
        for (int j = 0; j < gameMap.width; j++)
        {
            gameMap.grid[i][j] = 0;
            gameMap.modifiers[i][j] = 0;
        }
    }
    return 0;
}