#include "graphics.h"
#include "defs.h"

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static color_t* colorBuffer = NULL;
static SDL_Texture* colorBufferTexture;

bool initializeWindow(void) {
  if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
    fprintf(stderr, "Error initalizing SDL. \n");
    return false;
  }

  SDL_DisplayMode display_mode;
  SDL_GetCurrentDisplayMode(0, &display_mode);
  int fullScreenWidth = display_mode.w;
  int fullScreenHeight = display_mode.h;

  window = SDL_CreateWindow(
    NULL, 
    SDL_WINDOWPOS_CENTERED, 
    SDL_WINDOWPOS_CENTERED,
    fullScreenWidth * 0.9, 
    fullScreenHeight * 0.9, 
    SDL_WINDOW_BORDERLESS);

  if (!window) {
    fprintf(stderr, "Error creating SDL window. \n");
    return false;
  }

  renderer = SDL_CreateRenderer(window, -1, 0);
  if (!renderer) {
    fprintf(stderr, "Error creating SDL Renderer. \n");
    return false;
  }

  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

  // Allocate memory for the color buffer in the memory
  colorBuffer = (color_t*) malloc(sizeof(Uint32) * (Uint32)WINDOW_WIDTH * (Uint32)WINDOW_HEIGHT);

  // Create an SDL_Texture to dispaly the color buffer
  colorBufferTexture = SDL_CreateTexture(
    renderer,
    SDL_PIXELFORMAT_RGBA32,
    SDL_TEXTUREACCESS_STREAMING,
    WINDOW_WIDTH,
    WINDOW_HEIGHT
  );

  return true;
}

void destroyWindow(void) {
  free(colorBuffer);
  SDL_DestroyTexture(colorBufferTexture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}


void clearColorBuffer(color_t color) {
  for (int i = 0; i < WINDOW_WIDTH * WINDOW_HEIGHT; i++) {
    colorBuffer[i] = color;
  }
}

void renderColorBuffer() {
  SDL_UpdateTexture(
    colorBufferTexture,
    NULL,
    colorBuffer,
    (int)((color_t)WINDOW_WIDTH * sizeof(Uint32))
  );
  SDL_RenderCopy(renderer, colorBufferTexture, NULL, NULL);

  SDL_RenderPresent(renderer);
}

void drawPixel(int x, int y, color_t color) {
  if (x >= 0 && x < WINDOW_WIDTH && y >= 0 && y < WINDOW_HEIGHT){
    colorBuffer[(WINDOW_WIDTH * y) + x] = color;
  }
}

void drawRect(int x, int y, int width, int height, color_t color) {
  for (int col = x; col <= (x + width); col++) {
    for (int row = y; row <= (y + height); row++) {
      drawPixel(col, row, color);
    }
  }
}

void drawLine(int x0, int y0, int x1, int y1, color_t color) {
    int delta_x = (x1 - x0);
    int delta_y = (y1 - y0);

    int longestSideLength = (abs(delta_x) >= abs(delta_y)) ? abs(delta_x) : abs(delta_y);

    float xInc = delta_x / (float)longestSideLength;
    float yInc = delta_y / (float)longestSideLength;

    float currentX = x0;
    float currentY = y0;

    for (int i = 0; i <= longestSideLength; i++) {
        drawPixel(round(currentX), round(currentY), color);
        currentX += xInc;
        currentY += yInc;
    }
}
