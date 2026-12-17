mkdir -p ../build/linux

if [[ "$1" == "-d" ]]; then
  gcc ../src/main.c -lSDL2 -lm -o ../build/linux/mv2d_d -g -O0
else
  gcc ../src/main.c -lSDL2 -lm -o ../build/linux/mv2d
fi