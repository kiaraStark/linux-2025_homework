excute_swap : main.o swap.o
	g++ -o excute_swap main.o swap.o

main.o : main.cpp swap.h
	g++ -o main.o -c main.cpp

swap.o : swap.cpp swap.h
	g++ -o swap.o -c swap.cpp