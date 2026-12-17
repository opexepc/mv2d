#pragma once

#include <SDL2/SDL.h>
#include "cam.h"
#include "static_config.h"

typedef struct ctx_t
{
  int w, h;
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Event event;
  cam_t cam;
} ctx_t;

static int ctx_init(ctx_t *ctx)
{
  if(SDL_Init(SDL_INIT_EVERYTHING))
    goto fail;

  ctx->window = SDL_CreateWindow(APP_NAME, 0, 0, ctx->w, ctx->h, SDL_WINDOW_SHOWN);
  if(!ctx->window)
    goto fail;
  
  ctx->renderer = SDL_CreateRenderer
  (
    ctx->window,
    -1,
    SDL_RENDERER_ACCELERATED
    | SDL_RENDERER_PRESENTVSYNC
  );
  if(!ctx->renderer)
    goto fail;

  ctx->cam.pos.x = -(float)ctx->w / 2 - 1;
  ctx->cam.pos.y = -(float)ctx->h / 2 - 1;
  ctx->cam.zoom = 1.0f;

  return 0;

fail:
  if(ctx->renderer)
    SDL_DestroyRenderer(ctx->renderer);
  if(ctx->window)
    SDL_DestroyWindow(ctx->window);
  SDL_Quit();

  return 1;
}

static void ctx_exit(ctx_t *ctx)
{
  SDL_DestroyRenderer(ctx->renderer);
  SDL_DestroyWindow(ctx->window);
  SDL_Quit();
}

static void ctx_render_begin(ctx_t *ctx)
{
  SDL_SetRenderDrawColor(ctx->renderer, 0, 0, 0, 255);
  SDL_RenderClear(ctx->renderer);
}

static void ctx_render_end(ctx_t *ctx)
{
  SDL_RenderPresent(ctx->renderer);
}

static void point_render(ctx_t *ctx, int x, int y, int w)
{
  if(w == 1)
  {
    SDL_RenderDrawPoint(ctx->renderer, x, y);
    return;
  }

  SDL_Rect p =
  {
    .x = x - w / 2,
    .y = y - w / 2,
    .w = w,
    .h = w
  };

  SDL_RenderFillRect(ctx->renderer, &p);
}

// from bert: https://gist.github.com/bert/1085538#file-plot_line-c
static void line_render(ctx_t *ctx, int x0, int y0, int x1, int y1, int w)
{
  int dx =  abs (x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs (y1 - y0), sy = y0 < y1 ? 1 : -1; 
  int err = dx + dy, e2; /* error value e_xy */
 
  for (;;){  /* loop */
    point_render(ctx, x0,y0, w);
    if (x0 == x1 && y0 == y1) break;
    e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; } /* e_xy+e_x > 0 */
    if (e2 <= dx) { err += dx; y0 += sy; } /* e_xy+e_y < 0 */
  }
}