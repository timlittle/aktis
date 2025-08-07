#ifndef PLAYER_H
#define PLAYER_H

#include "defs.h"
#include "map.h"
#include "graphics.h"

typedef struct Player {
  float x;
  float y;
  float width;
  float height;
  float turnDirection; // -1 for left, +1 for right
  float walkDirection; // -1 for back, +1 for forward
  float rotationAngle;
  float walkSpeed;
  float turnSpeed;
} player_t;

extern player_t player;

void movePlayer(float deltaTime);
void renderMapPlayer();

#endif
