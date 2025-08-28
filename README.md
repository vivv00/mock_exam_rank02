make level_01

./level_01/test_l1


leaks --atExit -- ./level_01/test_l1

to run all:

make

make run_all

make leaks_all

make asan_all
