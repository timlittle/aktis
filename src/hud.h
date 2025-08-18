#ifndef HUD_H
#define HUD_H

#include "graphics.h"
#include "upng.h"

#define NUM_WEAPONS 5

typedef struct {
  upng_t* upng;
  int width;
  int height;
  color_t* buffer;
} hud_asset_t;

static hud_asset_t weapons[NUM_WEAPONS];

void loadHudAssets(void);
void freeWeaponAssets(void);
void renderHud(void);

#endif // !HUD_H
