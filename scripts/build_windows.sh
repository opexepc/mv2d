mkdir -p ../build/linux

if [[ "$1" == "-d" ]]; then
  x86_64-w64-mingw32-gcc ../src/main.c -L../SDL2_WIN/SDL2-2.32.10/x86_64-w64-mingw32/lib -lSDL2 -lm -lSDL2main -lmingw32 -I../SDL2_WIN/SDL2-2.32.10/x86_64-w64-mingw32/include -o ../build/windows/mv2d_d.exe -g -O0
else
  x86_64-w64-mingw32-gcc ../src/main.c -L../SDL2_WIN/SDL2-2.32.10/x86_64-w64-mingw32/lib -lSDL2 -lm -lSDL2main -lmingw32 -I../SDL2_WIN/SDL2-2.32.10/x86_64-w64-mingw32/include -o ../build/windows/mv2d.exe
fi