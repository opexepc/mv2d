#pragma once

#include "ctx.h"

static void cartesian_render(ctx_t *ctx)
{
  vec2_t ox = 
  {
    .x = 0,
    .y = -ctx->cam.pos.y * ctx->cam.zoom
  };

  vec2_t oy = 
  {
    .x = -ctx->cam.pos.x * ctx->cam.zoom,
    .y = 0,
  };

  // ox
  line_render(ctx, 0, ox.y, ctx->w, ox.y, CARTESIAN_AXES_WIDTH);

  // oy
  line_render(ctx, oy.x, 0, oy.x, ctx->h, CARTESIAN_AXES_WIDTH);
  
  // top arrow
  line_render(ctx, oy.x, 0, oy.x + 10, 10, CARTESIAN_AXES_WIDTH);
  line_render(ctx, oy.x, 0, oy.x - 10, 10, CARTESIAN_AXES_WIDTH);

  // right arrow
  line_render(ctx, ctx->w, ox.y, ctx->w - 10, ox.y - 10, CARTESIAN_AXES_WIDTH);
  line_render(ctx, ctx->w, ox.y, ctx->w - 10, ox.y + 10, CARTESIAN_AXES_WIDTH);
}