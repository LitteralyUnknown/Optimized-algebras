NPROC ?= 4

all: main.exe

main.exe: main.cpp algebras.cpp algebras.h
	mpic++ main.cpp algebras.cpp -o main.exe

run: main.exe
	mpirun -np $(NPROC) ./main.exe

clean:
	rm -f main.exe
