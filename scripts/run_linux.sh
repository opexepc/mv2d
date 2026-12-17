if [[ "$1" == "-d" ]]; then
  gdb ../build/linux/mv2d_d
else
  ../build/linux/mv2d ../configs/example_2.txt
fi