# Math Visualizer 2D  
### By opexepc (2026)

### V 0.1

![face example draw](demo/example_1.png)
*example_1.png*  

![flower example draw](demo/example_2.png)
*example_2.png*  

### Support render:
  - conic sections
  - trigonometric functions

### Config syntax:
  1. type of line:  
        [c] for conic section  
        [t] for trigonometric

  2. transform values:  
        {x_offset, y_offset, angle, x_scale, y_scale}

  3. line values:  
        {a, b, c, d, e, f} for conic section
        {a, w, f, y0, function type} for trigonometric

  4. restrictions:  
        {a, b, c}

### Config example:
```
[t] (300, 200, -5, 1, 1) {120, 0.008, 0, 0, cos} {1, 0, 1000} {-1, 0, 1300}  
[c] (100, 55, 45, 1, 1) {-1, 0, 1, 0, 0, -100000} {-1, 0, 0}
```

### Control:
  - mouse scroll for scaling or CTRL + PLUS / MINUS
  - mouse drag and drop for move camera
  - [L] for loading formulas
  - [C] for on / off cartesian render

### Supported platform:
  - Linux 64 bit
  - Windows 64 bit

### Dependencies:
  1. GCC or MinGW
  2. SDL2
  3. GIT

### Build and Run:
  #### 1. install GIT
  ```
  sudo pacman -S git
  ```
  #### 2. clone repo and go to scripts
  ```
  git clone https://github.com/opexepc/mv2d.git
  cd mv2d/scripts
  ```
  #### 3. install compiler:
  ```
  sudo pacman -S gcc # for Linux build
  sudo pacman -S mingw-w64-gcc # for Windows build
  ```
  #### 4. install SDL2 (if not already installed):  
  - for Linux:
  ```
  sudo pacman -S sdl2 # for Linux
  ```
  - for Windows (cross-compilation from Linux):
  ```
  mkdir -p ../SDL2_WIN # make library dir
  mkdir -p ../build/windows # make build dir for copy dll file

  wget -P ../SDL2_WIN https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-devel-2.32.10-mingw.tar.gz # download

  tar xvzf ../SDL2_WIN/SDL2-devel-2.32.10-mingw.tar.gz -C ../SDL2_WIN # extract
  cp ../SDL2_WIN/SDL2-2.32.10/x86_64-w64-mingw32/bin/SDL2.dll ../build/windows # copy dll
  ```
  #### 5. run build script
  ```
  ./build_linux.sh # for Linux
  ./build_windows.sh # for Windows

  ./build_linux.sh -d # for Linux debug
  ./build_windows.sh -d # for Windows debug
  ```
  #### 6. run app
  - from terminal
  ```
  ./run_linux.sh # for Linux
  ./run_windows.sh # for Windows

  ./run_linux.sh -d # for Linux debug
  ./run_windows.sh -d # for Windows debug
  ```
  - from GUI file manager:  
      create file 'path.txt' and write to this path to config