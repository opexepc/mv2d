if [[ "$1" == "-d" ]]; then
  gdb ../build/windows/mv2d_d.exe
else
  ../build/windows/mv2d.exe ../configs/example_1.txt
fi