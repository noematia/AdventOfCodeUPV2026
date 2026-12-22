.PHONY: dia1
.PHONY: dia6
.PHONY: dia6Hash
.PHONY: dia7
.PHONY: all

bin\dia1.exe: Dia1/v1/dia1.cpp
	g++ -o bin/dia1.exe Dia1/v1/dia1.cpp -I include

dia1: bin\dia1.exe

bin\dia6.exe: Dia6/dia6.cpp
	g++ -o bin/dia6.exe Dia6/dia6.cpp -I include

dia6: bin\dia6.exe

bin\dia6Hash.exe: Dia6Hash.cpp
	g++ -o bin/dia6Hash.exe Dia6Hash.cpp -I include

dia6Hash: bin\dia6Hash.exe

bin\dia7.exe: Dia7/dia7.cpp
	g++ -o bin/dia7.exe Dia7/dia7.cpp -I include

dia7: bin\dia7.exe

all: dia1 dia6 dia6Hash dia7
