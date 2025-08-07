#ifndef WALL_H
#define WALL_H
#include "defs.h"
#include "graphics.h"
#include "player.h"
#include "ray.h"
#include "upng.h"
#include <math.h>

#define NUM_WALLS 16

typedef struct {
  upng_t* upng;
  int width;
  int height;
  color_t* buffer;
} wall_t;

wall_t walls[NUM_WALLS];

void changeColorIntensity(color_t* color, float factor);
void renderWallProjection(void);
void loadWallsTextures(void);
void renderWalls(void);
void freeWallTextures(void);

#endif
