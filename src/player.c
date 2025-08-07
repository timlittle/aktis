#include "player.h"
#include "defs.h"
#include "utils.h"

player_t player = {
    .x = 96,
    .y = 96,
    .width = 1,
    .height = 1,
    .turnDirection = 0,
    .walkDirection = 0,
    .rotationAngle = PI * 2 ,
    .walkSpeed = 200,
    .turnSpeed = 120 * (PI / 180),
};

void movePlayer(float deltaTime) {
  player.rotationAngle += player.turnDirection * player.turnSpeed * deltaTime;
  normalizeAngle(&player.rotationAngle);

  float moveStep = player.walkDirection * player.walkSpeed * deltaTime;

  float newPlayerX = player.x + cos(player.rotationAngle) * moveStep;
  float newPlayerY = player.y + sin(player.rotationAngle) * moveStep;

  if (!mapHasWallAt(newPlayerX, newPlayerY)) {
    player.x = newPlayerX;
    player.y = newPlayerY;
  }
}

void renderMapPlayer() {
  drawRect(
    player.x * MINIMAP_SCALE_FACTOR, 
    player.y * MINIMAP_SCALE_FACTOR,
    player.width,
    player.height,
    0xFFFFFFFF
  );
}
