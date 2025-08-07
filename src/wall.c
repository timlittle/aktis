#include "wall.h"
#include "upng.h"

// Change the color intentity based on a facor value between 0 and 1
void changeColorIntensity(color_t* color, float factor){
  color_t a = (*color & 0xFF000000);
  color_t r = (*color & 0x00FF0000) * factor;
  color_t g = (*color & 0x0000FF00) * factor;
  color_t b = (*color & 0x000000FF) * factor;

  *color = a | (r & 0x00FF0000) | (g & 0x0000FF00) | ( b & 0x000000FF);
}

void loadWallsTextures() {
  upng_t *upng;
  wall_t tileMap;

  upng = upng_new_from_file("./images/walls-3.png");
  if (upng != NULL) {
    upng_decode(upng);
    if (upng_get_error(upng) == UPNG_EOK) {
      tileMap.upng = upng;
      tileMap.width = upng_get_width(upng);
      tileMap.height = upng_get_height(upng);
      tileMap.buffer = (color_t *)upng_get_buffer(upng);
     } else {
      upng_free(upng);
      return;
    }
  }

  int tileX = tileMap.width / TILE_SIZE;
  int tileY = tileMap.height / TILE_SIZE;
  int totalTile = tileX * tileY;

  for (int ty = 0; ty < tileY; ty++){
    for (int tx = 0; tx < tileX; tx++) {
      int tileIndex = (ty * tileX) + tx;

      walls[tileIndex].width = TILE_SIZE;
      walls[tileIndex].height = TILE_SIZE;
      walls[tileIndex].buffer = malloc(TILE_SIZE * TILE_SIZE * sizeof(color_t));
      walls[tileIndex].upng = NULL;

      for (int row = 0; row < TILE_SIZE; row++) {
        // Work out the y offset base of the width of the PNG
        int srcY = (ty * TILE_SIZE) + row;

        // Calculate the size of the row offset
        int srcOffset = (srcY * tileMap.width) + (tx * TILE_SIZE);

        // The destination offset in the new buffer
        int dstOffset = row * TILE_SIZE;

        // Copy the row
        memcpy(&walls[tileIndex].buffer[dstOffset], &tileMap.buffer[srcOffset], TILE_SIZE * sizeof(color_t));
      }
    }
  }
  upng_free(tileMap.upng);
}

void freeWallTextures() {
  for (int i = 0; i < NUM_WALLS; i++) {
    free(walls[i].buffer);
  }
}


void renderWalls() {
  float startX = (WINDOW_WIDTH / 2) - (TILE_SIZE / 2);
  float startY = (WINDOW_HEIGHT / 2) - (TILE_SIZE / 2);

  wall_t tile = walls[0];

  for (int y =0; y < tile.height; y++){
    for (int x = 0 ; x < tile.width; x++) {
      int index = y * tile.width +x;
      color_t color = tile.buffer[index];

      int drawX = startX + x;
      int drawY = startY + y;
      drawPixel(drawX,drawY, color);
    }
  }
}

void renderWallProjection(void) {
  for (int x = 0; x < NUM_RAYS; x++) {

    // Calculate the perpendicular distance to avoid the fish-eye distortion
    float perpDistance = rays[x].distance * cos(rays[x].angle - player.rotationAngle);

    // Calculate the wall height
    float wallHeight = (TILE_SIZE/perpDistance) * DIST_PROJ_PLANE ;

    // Calculate the top of the wall
    int wallTopY = (WINDOW_HEIGHT/2) - (wallHeight/2);
    wallTopY = wallTopY < 0 ? 0 : wallTopY;

    // Calculate the bottom of the wall
    int wallBottomY = (WINDOW_HEIGHT/2) + (wallHeight/2);
    wallBottomY = wallBottomY > WINDOW_HEIGHT ? WINDOW_HEIGHT : wallBottomY;

    // Render the ceiling
    for (int y = 0; y < wallTopY; y++){
      drawPixel(x,y,0xFF111122);
    }

    // Draw the textured wall
    int textureOffsetX;
    if (rays[x].wasHitVertical) {
      textureOffsetX = (int)rays[x].wallHitY % TILE_SIZE;
    } else {
      textureOffsetX = (int)rays[x].wallHitX % TILE_SIZE;
    }

    // get the correct texture id number from the map content
    int texNum = rays[x].texture - 1;

    // Query the upng for width and height
    int textureWidth = walls[texNum].width;
    int textureHeight = walls[texNum].height;

    // Render the walls
    for (int y = wallTopY; y < wallBottomY; y++){

      // Set the color of the wall, based on the texture
      int distanceFromTop = y + (wallHeight/2) - (WINDOW_HEIGHT/2);
      int textureOffsetY = distanceFromTop * ((float)textureHeight / wallHeight);

      // Set the colour based on the texture
      color_t* wallTextureBuffer = (color_t*) walls[texNum].buffer;
      color_t texelColor = wallTextureBuffer[(textureWidth * textureOffsetY) + textureOffsetX];

      // Make the pixel color darker if hit vertical
      if (rays[x].wasHitVertical) {
        changeColorIntensity(&texelColor, 0.7);
      }
      drawPixel(x, y, texelColor);
    }

    // Render the floor
    for (int y = wallBottomY; y < WINDOW_HEIGHT; y++){
      drawPixel(x, y, 0xFF221111);
    }
  }
}

