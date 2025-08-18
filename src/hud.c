#include "hud.h"
#include "upng.h"

void loadHudAssets(void) {
  upng_t *upng;
  hud_asset_t hudMap;

  upng = upng_new_from_file("./images/gun.png");
  if (upng != NULL) {
    upng_decode(upng);
    if (upng_get_error(upng) == UPNG_EOK) {
      hudMap.upng = upng;
      hudMap.width = upng_get_width(upng);
      hudMap.height = upng_get_height(upng);
      hudMap.buffer = (color_t *)upng_get_buffer(upng);
    } else {
      upng_free(upng);
      return;
    }
  }

  int tileX = hudMap.width / TILE_SIZE;
  int tileY = hudMap.height / TILE_SIZE;
  int totalTile = tileX * tileY;

  for (int ty = 0; ty < tileY; ty++) {
    for (int tx = 0; tx < tileX; tx++) {
      int tileIndex = (ty * tileX) + tx;

      weapons[tileIndex].width = TILE_SIZE;
      weapons[tileIndex].height = TILE_SIZE;
      weapons[tileIndex].buffer =
          malloc(TILE_SIZE * TILE_SIZE * sizeof(color_t));
      weapons[tileIndex].upng = NULL;

      for (int row = 0; row < TILE_SIZE; row++) {
        // Work out the y offset base of the width of the PNG
        int srcY = (ty * TILE_SIZE) + row;

        // Calculate the size of the row offset
        int srcOffset = (srcY * hudMap.width) + (tx * TILE_SIZE);

        // The destination offset in the new buffer
        int dstOffset = row * TILE_SIZE;

        // Copy the row
        memcpy(&weapons[tileIndex].buffer[dstOffset], &hudMap.buffer[srcOffset],
               TILE_SIZE * sizeof(color_t));
      }
    }
  }

  upng_free(hudMap.upng);
}

void renderHud() {
  int scale_factor = 8;

  float startX = (WINDOW_WIDTH / 2) - ((TILE_SIZE * scale_factor) / 2);
  float startY = WINDOW_HEIGHT - (TILE_SIZE * scale_factor);

  hud_asset_t tile = weapons[0];

  for (int y = 0; y < tile.height; y++) {
    for (int x = 0; x < tile.width; x++) {
      int index = y * tile.width + x;
      color_t color = tile.buffer[index];

      int drawX = startX + (x * scale_factor);
      int drawY = startY + (y * scale_factor);
      if (color != 0xFFFF00FF && color != 0xff880098) {
        for (int sx = 0; sx < scale_factor; sx++){
          for (int sy = 0; sy < scale_factor; sy++) {
            drawPixel(drawX + sx, drawY + sy, color);
          }
        }
      }
    }
  }
}

void freeWeaponAssets(void) {
  for (int i = 0; i < NUM_WEAPONS; i++) {
    free(weapons[i].buffer);
  }
}
