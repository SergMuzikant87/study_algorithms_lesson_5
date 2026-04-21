CC = g++
FLAGS = -O2 -Wall -std=c++11 -g
build:
	$(CC) $(FLAGS) -c pyramid.cpp -o pyramid.o
	$(CC) $(FLAGS) -c dynamic_array.cpp -o dynamic_array.o
	$(CC) $(FLAGS) -c main.cpp -o main.o
	$(CC) $(FLAGS) pyramid.o dynamic_array.o main.o -o programm
	
	
    
