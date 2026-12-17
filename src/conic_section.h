#pragma once

#include "ctx.h"
#include "restriction.h"
#include "transform.h"

typedef struct conic_section_t
{
  float a, b, c, d, e ,f;

  restriction_t restrictions[CONIC_SECTION_MAX_RESTRICTION_COUNT];
  int restriction_count;

  mat3_t transform_mat;
} conic_section_t;

static void conic_section_render_point(ctx_t *ctx, conic_section_t *cs, float x, float y)
{
  for(int i = 0; i < cs->restriction_count; ++i)
  {
    if(!restriction_check(cs->restrictions[i], x, y))
      return;
  }

  vec3_t v = vec3_mult_mat3((vec3_t){x, y, 1}, cs->transform_mat);
  x = v.x;
  y = v.y;

  point_render
  (
    ctx,
    (x - ctx->cam.pos.x) * ctx->cam.zoom,
    (-y - ctx->cam.pos.y) * ctx->cam.zoom,
    CONIC_SECTION_LINES_WIDTH
  );
}

static void conic_section_render_by_y(ctx_t *ctx, conic_section_t *cs)
{
  bounds_t bounds = get_bounds(ctx, cs->transform_mat);

  for(float fy = bounds.min_y; fy < bounds.max_y; fy += bounds.step)
  {
    if(cs->a == 0)
    {
      float b = cs->b * fy + cs->d;
      float c = cs->c * fy * fy + cs->e * fy + cs->f;

      if(b != 0)
      {
        float fx = -c / b;
        conic_section_render_point(ctx, cs, fx, fy);
      }

      continue;
    }

    float discriminant =
      (cs->b * fy + cs->d) *
      (cs->b * fy + cs->d) -
      4.0f * cs->a *
      (cs->c * fy * fy + cs->e * fy + cs->f);

    if(discriminant < 0)
      continue;
    
    if(discriminant == 0)
    {
      float fx = (-cs->b * fy - cs->d) / (2.0f * cs->a);
      conic_section_render_point(ctx, cs, fx, fy);
    }
    else
    {
      float discriminant_root = sqrt(discriminant);

      float fx_1 = (-cs->b * fy - cs->d + discriminant_root) / (2 * cs->a);
      float fx_2 = (-cs->b * fy - cs->d - discriminant_root) / (2 * cs->a);

      conic_section_render_point(ctx, cs, fx_1, fy);
      conic_section_render_point(ctx, cs, fx_2, fy);
    }
  }
}

static void conic_section_render_by_x(ctx_t *ctx, conic_section_t *cs)
{
  bounds_t bounds = get_bounds(ctx, cs->transform_mat);

  for(float fx = bounds.min_x; fx < bounds.max_x; fx += bounds.step)
  {
    if(cs->c == 0)
    {
      float b = cs->b * fx + cs->e;
      float c = cs->a * fx * fx + cs->d * fx + cs->f;

      if(b != 0)
      {
        float fy = -c / b;
        conic_section_render_point(ctx, cs, fx, fy);
      }

      continue;
    }

    float discriminant =
      (cs->b * fx + cs->e) *
      (cs->b * fx + cs->e) -
      4.0f * cs->c *
      (cs->a * fx * fx + cs->d * fx + cs->f);

    if(discriminant < 0)
      continue;
    
    if(discriminant == 0)
    {
      float fy = (-cs->b * fx - cs->e) / (2.0f * cs->c);
      conic_section_render_point(ctx, cs, fx, fy);
    }
    else
    {
      float discriminant_root = sqrt(discriminant);

      float fy_1 = (-cs->b * fx - cs->e + discriminant_root) / (2 * cs->c);
      float fy_2 = (-cs->b * fx - cs->e - discriminant_root) / (2 * cs->c);

      conic_section_render_point(ctx, cs, fx, fy_1);
      conic_section_render_point(ctx, cs, fx, fy_2);
    }
  }
}

static void conic_section_render(ctx_t *ctx, conic_section_t *cs)
{
  conic_section_render_by_y(ctx, cs);
  conic_section_render_by_x(ctx, cs);
}