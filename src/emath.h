#pragma once

#include <math.h>

typedef struct vec2_t
{
  float x, y;
} vec2_t;

typedef union vec3_t
{
  struct
  {
    float x, y, z;
  };
  float arr[3];
} vec3_t;

typedef struct mat3_t
{
  float arr[3][3];
} mat3_t;

typedef struct mat2_t
{
  float arr[2][2];
} mat2_t;

static mat3_t mat3_mult_mat3(mat3_t m1, mat3_t m2)
{
  mat3_t res = {0};
 for(int i = 0; i < 3; ++i)
    for(int j = 0; j < 3; ++j)
      for(int k = 0; k < 3; ++k)
        res.arr[i][j] += m1.arr[i][k] * m2.arr[k][j]; 

  return res;
}

static vec3_t vec3_mult_mat3(vec3_t v, mat3_t m)
{
  vec3_t res = {0};
  for(int i = 0; i < 3; ++i)
    for(int j = 0; j < 3; ++j)
      res.arr[i] += m.arr[i][j] * v.arr[j];

  return res;
}

static float get_mat3_det(mat3_t m)
{
  float res =
  (
    m.arr[0][0] * m.arr[1][1] * m.arr[2][2] +
    m.arr[0][1] * m.arr[1][2] * m.arr[2][0] +
    m.arr[0][2] * m.arr[1][0] * m.arr[2][1]
  ) -
  (
    m.arr[0][2] * m.arr[1][1] * m.arr[2][0] +
    m.arr[0][0] * m.arr[1][2] * m.arr[2][1] +
    m.arr[0][1] * m.arr[1][0] * m.arr[2][2]
  );
  return res;
}

static float get_mat2_det(mat2_t m)
{
  float res =
    m.arr[0][0] * m.arr[1][1] -
    m.arr[1][0] * m.arr[0][1];
  return res;
}

static float get_mat3_minor(mat3_t m, int ti, int tj)
{
  mat2_t mi = {0};
  int mi_i = 0, mi_j = 0;

  for(int i = 0; i < 3; ++i)
  {
    if(i == ti)
      continue;

    mi_j = 0;
    for(int j = 0; j < 3; ++j)
    {
      if(j == tj)
        continue;

      mi.arr[mi_i][mi_j++] = m.arr[i][j];
    }
    ++mi_i;
  }

  return
    get_mat2_det(mi);
}

static mat3_t get_mat3_inverse(mat3_t m)
{
  mat3_t res = {0};
  float det = get_mat3_det(m);

  if(det == 0)
    return res;

  for(int i = 0; i < 3; ++i)
    for(int j = 0; j < 3; ++j)
      res.arr[i][j] = get_mat3_minor(m, j, i) / det;

  res.arr[0][1] *= -1;
  res.arr[1][0] *= -1;
  res.arr[1][2] *= -1;
  res.arr[2][1] *= -1;
  return res;
}

static float cotanf(float x)
{
  return
    cosf(x) / sinf(x);
}

static float acotanf(float x)
{
  return
    atan2f(1.0f, x);
}

