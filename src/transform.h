#pragma once

#include "ctx.h"

typedef struct offset_t
{
  float x, y;
} offset_t;

typedef struct scale_t
{
  float x, y;
} scale_t;

typedef struct transform_t
{
  offset_t offset;
  scale_t scale;
  float angle;
} transform_t;

typedef struct bounds_t
{
  float min_x, max_x;
  float min_y, max_y;
  float step;
} bounds_t;

static mat3_t transform_get_finaly_mat(transform_t transform)
{
  mat3_t t = 
  {
    .arr =
    {
      {1, 0, transform.offset.x},
      {0, 1, transform.offset.y},
      {0, 0, 1}
    }
  };

  mat3_t s = 
  {
    .arr =
    {
      {transform.scale.x, 0, 0},
      {0, transform.scale.y, 0},
      {0, 0, 1}
    }
  };

  float cos = cosf(transform.angle);
  float sin = sinf(transform.angle);

  mat3_t r =
  {
    .arr =
    {
      {cos, -sin, 0},
      {sin, cos, 0},
      {0, 0, 1}
    }
  };

  return mat3_mult_mat3(mat3_mult_mat3(t, s), r);
}

static bounds_t get_bounds(ctx_t *ctx, mat3_t m)
{
  bounds_t res;
  mat3_t m_inv = get_mat3_inverse(m);

  float left = ctx->cam.pos.x;
  float right = ctx->cam.pos.x + ctx->w / ctx->cam.zoom;
  float top = -ctx->cam.pos.y;
  float bottom = -ctx->cam.pos.y - ctx->h / ctx->cam.zoom;

  vec3_t edges[4] =
  {
    {left, top, 1},
    {right, top, 1},
    {left, bottom, 1},
    {right, bottom, 1}
  };

  for(int i = 0; i < 4; ++i)
    edges[i] = vec3_mult_mat3(edges[i], m_inv);

  res.min_x = edges[0].x;
  res.max_x = edges[0].x;
  res.min_y = edges[0].y;
  res.max_y = edges[0].y;

  for(int i = 1; i < 4; ++i)
  {
    res.min_x = fminf(res.min_x, edges[i].x);
    res.max_x = fmaxf(res.max_x, edges[i].x);
    res.min_y = fminf(res.min_y, edges[i].y);
    res.max_y = fmaxf(res.max_y, edges[i].y);
  }

  float sx = hypotf(m.arr[0][0], m.arr[1][0]);
  float sy = hypotf(m.arr[0][1], m.arr[1][1]);

  res.step = 0.5f / (ctx->cam.zoom * fmaxf(sx, sy));

  return res;
}