#ifndef RAY_H
#define RAY_H

#include "defs.h"
#include "map.h"
#include "player.h"
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include "utils.h"

typedef struct Ray {
  float angle;
  float wallHitX;
  float wallHitY;
  float distance;
  bool wasHitVertical;
  int texture;
} ray_t;

extern ray_t rays[NUM_RAYS];

void normalizeAngle(float* angle);
float distanceBetweenPoints(float x1, float y1, float x2, float y2);
bool isRayFacingUp(float angle);
bool isRayFacingDown(float angle);
bool isRayFacingLeft(float angle);
bool isRayFacingRight(float angle);
void castAllRays(void);
void castRay(float rayAngle, int stripId);
void renderMapRays(void);

#endif
