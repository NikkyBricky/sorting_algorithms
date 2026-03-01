.PHONY: default, clean, run

default: main

run: main
	./main 10 -10 12
main: main.o algs.o
	g++ main.o algs.o -o main

algs.o: algs.cpp
	g++ -c algs.cpp

main.o: main.cpp
	g++ -c main.cpp

clean:
	rm *.o main
