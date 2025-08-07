#ifndef SPRITE_H
#define SPRITE_H

#include "defs.h"
#include "graphics.h"
#include "player.h"
#include "upng.h"

#define NUM_SPRITES 16

typedef struct {
  int height;
  int width;
  color_t* buffer;
  upng_t* upng;
} sprite_texture_t;

typedef struct {
  float x;
  float y;
  float distance;
  float angle;
  bool visible;
  int texture;
} sprite_t;

sprite_texture_t spriteTextures[NUM_SPRITES];

void renderMapSprites(void);
void renderSpriteProjection(void);
void loadSpriteTextures(void);
void freeSpriteTextures(void);

#endif
