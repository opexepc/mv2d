#pragma once

#include "ctx.h"
#include "emath.h"
#include "restriction.h"
#include "transform.h"

typedef struct trigonometric_t
{
  float a, w, f, y0;
  float (*func_for_y)(float);
  float (*func_for_x)(float);
  float period;

  restriction_t restrictions[TRIGONOMETRIC_MAX_RESTRICTION_COUNT];
  int restriction_count;

  mat3_t transform_mat;
} trigonometric_t;

static void trigonometric_render_point(ctx_t *ctx, trigonometric_t *trig, float x, float y)
{
  for(int i = 0; i < trig->restriction_count; ++i)
  {
    if(!restriction_check(trig->restrictions[i], x, y))
      return;
  }

  vec3_t v = vec3_mult_mat3((vec3_t){x, y, 1}, trig->transform_mat);
  x = v.x;
  y = v.y;

  point_render
  (
    ctx,
    (x - ctx->cam.pos.x) * ctx->cam.zoom,
    (-y - ctx->cam.pos.y) * ctx->cam.zoom,
    TRIGONOMETRIC_LINES_WIDTH
  );
}

static void trigonometric_render_by_y(ctx_t *ctx, trigonometric_t *trig)
{
  bounds_t bounds = get_bounds(ctx, trig->transform_mat);
  float period = fabs(trig->period / trig->w);

  for(float fy = bounds.min_y; fy < bounds.max_y; fy += bounds.step)
  {
    float fx = (trig->func_for_y((fy - trig->y0) / trig->a) - trig->f) / trig->w;

    fx += ceilf((bounds.min_x - fx) / period) * period;
    for(; fx <= bounds.max_x; fx += period)
      trigonometric_render_point(ctx, trig, fx, fy);

    if(trig->func_for_y == acosf)
      fx = (-trig->func_for_y((fy - trig->y0) / trig->a) - trig->f) / trig->w;
    else if(trig->func_for_y == asinf)
      fx = (M_PI - trig->func_for_y((fy - trig->y0) / trig->a) - trig->f) / trig->w;

    fx += ceilf((bounds.min_x - fx) / period) * period;
    for(; fx <= bounds.max_x; fx += period)
      trigonometric_render_point(ctx, trig, fx, fy);
  }
}

static void trigonometric_render_by_x(ctx_t *ctx, trigonometric_t *trig)
{
  bounds_t bounds = get_bounds(ctx, trig->transform_mat);

  for(float fx = bounds.min_x; fx < bounds.max_x; fx += bounds.step)
  {
    float fy = trig->a * trig->func_for_x(trig->w * fx + trig->f) + trig->y0;
    trigonometric_render_point(ctx, trig, fx, fy);
  }
}

static void trigonometric_render(ctx_t *ctx, trigonometric_t *trig)
{
  trigonometric_render_by_y(ctx, trig);
  trigonometric_render_by_x(ctx, trig);
}