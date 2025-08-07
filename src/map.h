#ifndef MAP_H
#define MAP_H
#include "graphics.h"
#include <stdbool.h>

#define MAP_NUM_ROWS 20
#define MAP_NUM_COLS 20

bool mapHasWallAt(float x, float y);
void renderMapGrid(void);
int getMapAt(int i, int j);
bool isInsideMap(int x, int y);

#endif
