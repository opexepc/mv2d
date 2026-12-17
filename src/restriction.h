#pragma once

typedef struct restriction_t
{
  float a, b, c;
} restriction_t;

static char restriction_check(restriction_t r, float x, float y)
{
  return
    r.a * x + r.b * y + r.c >= 0;
}