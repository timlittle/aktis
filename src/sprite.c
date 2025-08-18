#include "sprite.h"
#include "defs.h"
#include "upng.h"
#include "utils.h"
#include "ray.h"

#define WORLD_SPRITES 44
static sprite_t sprites[WORLD_SPRITES] = {
  // Lights
  {.x = 2.5 * TILE_SIZE, .y = 1.5 * TILE_SIZE, .texture = 0},
  {.x = 10.5 * TILE_SIZE, .y = 1.5 * TILE_SIZE, .texture = 0},
  {.x = 17.5 * TILE_SIZE, .y = 1.5 * TILE_SIZE, .texture = 0},
  {.x = 2.5 * TILE_SIZE, .y = 3.5 * TILE_SIZE, .texture = 0},
  {.x = 10.5 * TILE_SIZE, .y = 3.5 * TILE_SIZE, .texture = 0},
  {.x = 17.5 * TILE_SIZE, .y = 3.5 * TILE_SIZE, .texture = 0},
  {.x = 2.5 * TILE_SIZE, .y = 6.5 * TILE_SIZE, .texture = 0},
  {.x = 6.5 * TILE_SIZE, .y = 6.5 * TILE_SIZE, .texture = 0},
  {.x = 13.5 * TILE_SIZE, .y = 6.5 * TILE_SIZE, .texture = 0},
  {.x = 17.5 * TILE_SIZE, .y = 6.5 * TILE_SIZE, .texture = 0},
  {.x = 1.5 * TILE_SIZE, .y = 12.5 * TILE_SIZE, .texture = 0},
  {.x = 4.5 * TILE_SIZE, .y = 12.5 * TILE_SIZE, .texture = 0},
  {.x = 8.5 * TILE_SIZE, .y = 12.5 * TILE_SIZE, .texture = 0},
  {.x = 10.5 * TILE_SIZE, .y = 12.5 * TILE_SIZE, .texture = 0},
  {.x = 14.5 * TILE_SIZE, .y = 12.5 * TILE_SIZE, .texture = 0},
  {.x = 18.5 * TILE_SIZE, .y = 12.5 * TILE_SIZE, .texture = 0},
  {.x = 2.5 * TILE_SIZE, .y = 15.5 * TILE_SIZE, .texture = 0},
  {.x = 17.5 * TILE_SIZE, .y = 15.5 * TILE_SIZE, .texture = 0},
  {.x = 2.5 * TILE_SIZE, .y = 17.5 * TILE_SIZE, .texture = 0},
  {.x = 16.5 * TILE_SIZE, .y = 17.5 * TILE_SIZE, .texture = 0},
  {.x = 7.5 * TILE_SIZE, .y = 18.5 * TILE_SIZE, .texture = 0},
  {.x = 11.5 * TILE_SIZE, .y = 18.5 * TILE_SIZE, .texture = 0},

  // Table
  {.x = 18.5 * TILE_SIZE, .y = 1.5 * TILE_SIZE, .texture = 2},
  {.x = 1.5 * TILE_SIZE, .y = 7.5 * TILE_SIZE, .texture = 2},
  {.x = 9.5 * TILE_SIZE, .y = 9.5 * TILE_SIZE, .texture = 2},
  {.x = 9.5 * TILE_SIZE, .y = 15.5 * TILE_SIZE, .texture = 2},
  {.x = 16.5 * TILE_SIZE, .y = 18.5 * TILE_SIZE, .texture = 2},

  // Bed
  {.x = 3.5 * TILE_SIZE, .y = 12.5 * TILE_SIZE, .texture = 3},

  // Barrel
  {.x = 18.5 * TILE_SIZE, .y = 2.8 * TILE_SIZE, .texture = 4},
  {.x = 18.5 * TILE_SIZE, .y = 2.3 * TILE_SIZE, .texture = 4},
  {.x = 17.5 * TILE_SIZE, .y = 2.5 * TILE_SIZE, .texture = 4},
  {.x = 10.5 * TILE_SIZE, .y = 2.8 * TILE_SIZE, .texture = 4},
  {.x = 7.5 * TILE_SIZE, .y = 2.5 * TILE_SIZE, .texture = 4},
  {.x = 5.5 * TILE_SIZE, .y = 2.5 * TILE_SIZE, .texture = 4},
  {.x = 5.5 * TILE_SIZE, .y = 9.5 * TILE_SIZE, .texture = 4},
  {.x = 10.5 * TILE_SIZE, .y = 11.5 * TILE_SIZE, .texture = 4},
  {.x = 12.5 * TILE_SIZE, .y = 18.5 * TILE_SIZE, .texture = 4},
};

void loadSpriteTextures() {
  upng_t *upng;
  sprite_texture_t tileMap;

  upng = upng_new_from_file("./images/objects2.png");
  if (upng != NULL) {
    upng_decode(upng);
    if (upng_get_error(upng) == UPNG_EOK) {
      tileMap.upng = upng;
      tileMap.width =  upng_get_width(upng);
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

      spriteTextures[tileIndex].width = TILE_SIZE;
      spriteTextures[tileIndex].height = TILE_SIZE;
      spriteTextures[tileIndex].buffer = malloc(TILE_SIZE * TILE_SIZE * sizeof(color_t));
      spriteTextures[tileIndex].upng = NULL;

      for (int row = 0; row < TILE_SIZE; row++) {
        // Work out the y offset base of the width of the PNG
        int srcY = (ty * TILE_SIZE) + row;

        // Calculate the size of the row offset
        int srcOffset = (srcY * tileMap.width) + (tx * TILE_SIZE);

        // The destination offset in the new buffer
        int dstOffset = row * TILE_SIZE;

        // Copy the row
        memcpy(&spriteTextures[tileIndex].buffer[dstOffset], &tileMap.buffer[srcOffset], TILE_SIZE * sizeof(color_t));
      }
    }
  }
  upng_free(tileMap.upng);
}

void freeSpriteTextures() {
  for (int i = 0; i < NUM_SPRITES; i++) {
    free(spriteTextures[i].buffer);
  }
}


void renderMapSprites(void) {
  for (int i = 0; i < WORLD_SPRITES; i++) {
    drawRect(
      sprites[i].x * MINIMAP_SCALE_FACTOR,
      sprites[i].y * MINIMAP_SCALE_FACTOR,
      2,
      2,
      (sprites[i].visible) ? 0xFF00FFFF : 0xFF444444
    );
  }
}

void renderSpriteProjection(void) {
  sprite_t visibleSprites[WORLD_SPRITES];
  int numVisibleSprites = 0;

  // Find sprites that are visible (inside the FOV)
  for (int i = 0; i < WORLD_SPRITES; i++) {
    float angleSpritePlayer = player.rotationAngle - atan2(sprites[i].y - player.y, sprites[i].x - player.x);

    // Make sure the angle is always between 0 and 180 degrees
    if (angleSpritePlayer > PI)
      angleSpritePlayer -= TWO_PI;
    if (angleSpritePlayer < -PI)
      angleSpritePlayer += TWO_PI;
    angleSpritePlayer = fabs(angleSpritePlayer);

    // If sprite angle is less than half the FOV plus a small error margin
    const float EPSILON = 0.2;
    if (angleSpritePlayer < (FOV_ANGLE / 2) + EPSILON) {
      sprites[i].visible = true;
      sprites[i].angle = angleSpritePlayer;
      sprites[i].distance = distanceBetweenPoints(sprites[i].x, sprites[i].y, player.x, player.y);
      visibleSprites[numVisibleSprites] = sprites[i];
      numVisibleSprites++;
    } else {
      sprites[i].visible = false;
    }
  }
 
  if (numVisibleSprites > 1) {
    // Use bubble sort to sort the sprites based on distance
    for (int i = 0; i < numVisibleSprites - 1; i++) {
      for (int j = i + 1; j < numVisibleSprites; j++) {
        if (visibleSprites[i].distance < visibleSprites[j].distance) {
          sprite_t tmpSprite = visibleSprites[i];
          visibleSprites[i] = visibleSprites[j];
          visibleSprites[j] = tmpSprite;
        }
      }
    }
  }

  // Rendering all the visible sprites
  for (int i = 0; i < numVisibleSprites; i++) {
    sprite_t sprite = visibleSprites[i];

    // Calculate the perpendicular distance of the sprite to prevent fish eye
    float perpDistance = sprite.distance * cos(sprite.angle);

    // Calculate the sprite projected height and width (the same, as sprites are squared)
    float spriteHeight = (TILE_SIZE / perpDistance) * DIST_PROJ_PLANE;
    float spriteWidth = spriteHeight;

    // Sprite top Y
    float spriteTopY = (WINDOW_HEIGHT / 2) - (spriteHeight / 2);
    spriteTopY = (spriteTopY < 0) ? 0 : spriteTopY;

    // Sprite bottom Y
    float spriteBottomY = (WINDOW_HEIGHT / 2) + (spriteHeight / 2);
    spriteBottomY = (spriteBottomY > WINDOW_HEIGHT) ? WINDOW_HEIGHT : spriteBottomY;

    // Calculate the sprite X position in the projection plane
    float spriteAngle = atan2(sprite.y - player.y, sprite.x - player.x) - player.rotationAngle;
    float spriteScreenPosX = tan(spriteAngle) * DIST_PROJ_PLANE;

    // SpriteLeftX
    float spriteLeftX = (WINDOW_WIDTH / 2) + spriteScreenPosX - (spriteWidth/2);

    // SpriteRightX
    float spriteRightX = spriteLeftX + spriteWidth;

    int textureWidth = spriteTextures[sprite.texture].width;
    int textureHeight = spriteTextures[sprite.texture].height; 

    // Loop all the x values
    for (int x = spriteLeftX; x < spriteRightX; x++) {
      float texelWidth = (textureWidth / spriteWidth);
      int textureOffsetX = (x - spriteLeftX) * texelWidth;

      // Loop all the y values
      for (int y = spriteTopY; y < spriteBottomY; y++) {
        if (x > 0 && x < WINDOW_WIDTH && y > 0 && y < WINDOW_HEIGHT) {

          int distanceFromTop = y + (spriteHeight / 2) - (WINDOW_HEIGHT / 2 );
          int textureOffsetY = distanceFromTop * (textureHeight / spriteHeight);

          color_t* spriteTextureBuffer = (color_t*)spriteTextures[sprite.texture].buffer;
          color_t textelColor = spriteTextureBuffer[(textureWidth * textureOffsetY) +  textureOffsetX];

          if (sprite.distance < rays[x].distance && textelColor != 0xFFFF00FF && textelColor != 0xff880098) {
            drawPixel(x,y,textelColor);
          }
        }
      }
    }
  }
}
