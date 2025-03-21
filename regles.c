#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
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

bool is_deadly(map *gameMap, coordinate coord)
{
    if (coord.x < 0 || coord.x >= gameMap->width || coord.y < 0 || coord.y >= gameMap->length)
        return false;
    if (gameMap->grid[coord.y][coord.x] == 1)
        return true;
    return false;
}

bool is_blocked(map *gameMap, coordinate coord)
{
    if (coord.x < 0 || coord.x >= gameMap->width || coord.y < 0 || coord.y >= gameMap->length)
        return false;
    if (gameMap->grid[coord.y][coord.x] == 2)
        return true;
    return false;
}

bool is_valid(map *gameMap, coordinate coord)
{
    if (coord.x < 0 || coord.x >= gameMap->width || coord.y < 0 || coord.y >= gameMap->length)
        return false;
    if (gameMap->grid[coord.y][coord.x] == 1 || gameMap->grid[coord.y][coord.x] == 2)
        return false;
    return true;
}

bool is_valid_move(map *gameMap, coordinate coord, int direction)
{
    switch (direction)
    {
    case NORD:
        coord.y--;
        break;
    case EST:
        coord.x++;
        break;
    case SUD:
        coord.y++;
        break;
    case OUEST:
        coord.x--;
        break;
    default:
        return false;
    }
    return is_valid(gameMap, coord);
}

bool is_valid_in_future(map *gameMap, coordinate coord)
{

    return true;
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