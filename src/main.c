#include "static_config.h"
#define SDL_MAIN_HANDLED

#include "app.h"

int main(int argc, char *argv[])
{
  char path[512] = {0};

  if(argc < 2)
  {
    FILE *f = fopen(CONFIG_WITH_PATH_NAME, "r");
    if(!f)
    {
      printf
      (
        "set config path in argument or create file \"%s\" and write path in this\n",
        CONFIG_WITH_PATH_NAME
      );
      return 1;
    }

    fscanf(f, "%511s", path);
    printf("NEW PAH = [%s]\n", path);

    if(fclose(f))
      return 1;
  }

  app_t app =
  {
    .ctx =
    {
      .w = 800,
      .h = 800
    },
    .config_path = argv[1]
  };

  if(path[0])
    app.config_path = path;

  app_init(&app);
  app_load_formulas(&app);

  while(1)
  {
    if(!app_event(&app))
      break;

    app_render(&app);
  }

  return 0;
}