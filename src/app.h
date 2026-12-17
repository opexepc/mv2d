#pragma once

#include "conic_section.h"
#include "ctx.h"
#include "cartesian.h"
#include <stdio.h>
#include <string.h>
#include "static_config.h"
#include "trigonometric.h"

typedef struct app_t
{
  ctx_t ctx;
  char *config_path;

  conic_section_t conic_sections[CONIC_SECTION_MAX_COUNT];
  trigonometric_t trigonometrcs[TRIGONOMETRIC_MAX_COUNT];
  int conic_section_count;
  int trigonometrc_count;
  
  char view_cartesian;
} app_t;

static int app_init(app_t *app)
{
  if(ctx_init(&app->ctx))
    return 1;

  app->conic_section_count = 0;
  app->trigonometrc_count = 0;

  app->view_cartesian = 1;

  return 0;
}

static void app_exit(app_t *app)
{
  ctx_exit(&app->ctx);
}

static int app_load_formulas(app_t *app)
{
  FILE *f = fopen(app->config_path, "r");
  if(!f)
    return 1;

  app->conic_section_count = 0;
  app->trigonometrc_count = 0;

  char buf[512] = {0};
  while(fgets(buf, sizeof(buf), f))
  {
    if(strchr(buf, '#'))
      continue;

    conic_section_t conic_section = {0};
    trigonometric_t trigonometrc = {0};
    transform_t transform;
    
    char trig_func_name[10] = {0};
    int n = 0;

    if
    (
      app->conic_section_count <= CONIC_SECTION_MAX_COUNT
      && sscanf
      (
        buf,
        "[c] {%f, %f, %f, %f, %f} {%f, %f, %f, %f, %f, %f} %n",
        &transform.offset.x,
        &transform.offset.y,
        &transform.angle,
        &transform.scale.x,
        &transform.scale.y,

        &conic_section.a,
        &conic_section.b,
        &conic_section.c,
        &conic_section.d,
        &conic_section.e,
        &conic_section.f,

        &n
      ) == 11
    )
    {
      char *ptr = buf + n;
      while(conic_section.restriction_count < 4)
      {
        restriction_t r;
        int n = 0;

        if
        (
          sscanf
          (
            ptr,
            " {%f, %f, %f} %n",
            &r.a,
            &r.b,
            &r.c,
            &n
          ) != 3 || n == 0
        )
          break;

        conic_section.restrictions[conic_section.restriction_count++] = r;
        ptr += n;
      }

      transform.angle = transform.angle * M_PI / 180.0f;
      conic_section.transform_mat = transform_get_finaly_mat(transform);
      app->conic_sections[app->conic_section_count++] = conic_section;
    }
    else if
    (
      app->trigonometrc_count < TRIGONOMETRIC_MAX_COUNT
      && sscanf
      (
        buf,
        "[t] {%f, %f, %f, %f, %f} {%f, %f, %f, %f, %9[^}]} %n",
        &transform.offset.x,
        &transform.offset.y,
        &transform.angle,
        &transform.scale.x,
        &transform.scale.y,

        &trigonometrc.a,
        &trigonometrc.w,
        &trigonometrc.f,
        &trigonometrc.y0,
        trig_func_name,

        &n
      ) == 10
    )
    {
      char *ptr = buf + n;
      while(trigonometrc.restriction_count < 4)
      {
        restriction_t r;
        int n = 0;

        if
        (
          sscanf
          (
            ptr,
            " {%f, %f, %f} %n",
            &r.a,
            &r.b,
            &r.c,
            &n
          ) != 3 || n == 0
        )
          break;

        trigonometrc.restrictions[trigonometrc.restriction_count++] = r;
        ptr += n;
      }

      if(strcmp(trig_func_name, "sin") == 0)
      {
        trigonometrc.func_for_x = sinf;
        trigonometrc.func_for_y = asinf;
        trigonometrc.period = 2 * M_PI;
      }
      else if(strcmp(trig_func_name, "cos") == 0)
      {
        trigonometrc.func_for_x = cosf;
        trigonometrc.func_for_y = acosf;
        trigonometrc.period = 2 * M_PI;
      }
      else if(strcmp(trig_func_name, "tan") == 0)
      {
        trigonometrc.func_for_x = tanf;
        trigonometrc.func_for_y = atanf;
        trigonometrc.period = M_PI;
      }
      else if(strcmp(trig_func_name, "ctan") == 0)
      {
        trigonometrc.func_for_x = cotanf;
        trigonometrc.func_for_y = acotanf;
        trigonometrc.period = M_PI;
      }
      else
        goto skip_add;

      transform.angle = transform.angle * M_PI / 180.0f;
      trigonometrc.transform_mat = transform_get_finaly_mat(transform);
      app->trigonometrcs[app->trigonometrc_count++] = trigonometrc;

skip_add: {}
    }
  }

  if(fclose(f))
    return 1;

  return 0;
}

// while run will return 1
static char app_event(app_t *app)
{
  while(SDL_PollEvent(&app->ctx.event))
  {
    if(app->ctx.event.type == SDL_QUIT)
      return 0;
    else if(app->ctx.event.type == SDL_MOUSEMOTION)
    {
      if(app->ctx.event.motion.state & SDL_BUTTON_LMASK)
      {
        app->ctx.cam.pos.x -= app->ctx.event.motion.xrel / app->ctx.cam.zoom;
        app->ctx.cam.pos.y -= app->ctx.event.motion.yrel / app->ctx.cam.zoom;
      }
    }
    else if(app->ctx.event.type == SDL_KEYDOWN)
    {
      if(app->ctx.event.key.keysym.sym == SDLK_l)
      {
        if(app_load_formulas(app))
          return 0;
      }
      if(app->ctx.event.key.keysym.sym == SDLK_c)
        app->view_cartesian = !app->view_cartesian;
      if(app->ctx.event.key.keysym.sym == SDLK_MINUS)
      {
        if(SDL_GetModState() & KMOD_CTRL)
        {
          float old_zoom = app->ctx.cam.zoom;
          int cx = -app->ctx.cam.pos.x * app->ctx.cam.zoom;
          int cy = -app->ctx.cam.pos.y * app->ctx.cam.zoom;

          app->ctx.cam.zoom /= KEYBOARD_SCALE_K;
          if(app->ctx.cam.zoom < 0.01f)
            app->ctx.cam.zoom = 0.01f;
          
          app->ctx.cam.pos.x += cx / old_zoom - cx / app->ctx.cam.zoom;
          app->ctx.cam.pos.y += cy / old_zoom - cy / app->ctx.cam.zoom;
        }
      }
      if(app->ctx.event.key.keysym.sym == SDLK_EQUALS)
      {
        if(SDL_GetModState() & KMOD_CTRL)
        {
          float old_zoom = app->ctx.cam.zoom;
          int cx = -app->ctx.cam.pos.x * app->ctx.cam.zoom;
          int cy = -app->ctx.cam.pos.y * app->ctx.cam.zoom;

          app->ctx.cam.zoom *= KEYBOARD_SCALE_K;
          if(app->ctx.cam.zoom > 100.0f)
            app->ctx.cam.zoom = 100.0f;
          
          app->ctx.cam.pos.x += cx / old_zoom - cx / app->ctx.cam.zoom;
          app->ctx.cam.pos.y += cy / old_zoom - cy / app->ctx.cam.zoom;
        }
      }
    }
    else if(app->ctx.event.type == SDL_MOUSEWHEEL)
    {
      int mx, my;
      SDL_GetMouseState(&mx, &my);

      float old_zoom = app->ctx.cam.zoom;

      if(app->ctx.event.wheel.y > 0)
        app->ctx.cam.zoom *= MOUSE_SCALE_K;
      else if(app->ctx.event.wheel.y < 0)
        app->ctx.cam.zoom /= MOUSE_SCALE_K;

      if(app->ctx.cam.zoom < 0.01f)
        app->ctx.cam.zoom = 0.01f;

      if(app->ctx.cam.zoom > 100.0f)
        app->ctx.cam.zoom = 100.0f;

      app->ctx.cam.pos.x += mx / old_zoom - mx / app->ctx.cam.zoom;
      app->ctx.cam.pos.y += my / old_zoom - my / app->ctx.cam.zoom;
    }
  }

  return 1;
}

static void app_render(app_t *app)
{
  ctx_render_begin(&app->ctx);

  SDL_SetRenderDrawColor(app->ctx.renderer, CARTESIAN_AXES_COLOR, 255);

  if(app->view_cartesian)
    cartesian_render(&app->ctx);

  SDL_SetRenderDrawColor(app->ctx.renderer, CONIC_SECTION_LINES_COLOR, 255);

  for(int i = 0; i < app->conic_section_count; ++i)
    conic_section_render(&app->ctx, &app->conic_sections[i]);

  SDL_SetRenderDrawColor(app->ctx.renderer, TRIGONOMETRIC_LINES_COLOR, 255);

  for(int i = 0; i < app->trigonometrc_count; ++i)
    trigonometric_render(&app->ctx, &app->trigonometrcs[i]);

  ctx_render_end(&app->ctx);
}