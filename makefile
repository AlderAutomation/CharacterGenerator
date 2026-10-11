# target: dependancy
#	action

CharGen: main.o Dice.o name.o 
	g++ main.o Dice.o name.o -o CharGen

main.o: main.cpp
	g++ -c main.cpp

Dice.o: Dice.cpp
	g++ -c Dice.cpp 

name.o: name.cpp
	g++ -c name.cpp

clean: 
	rm *.o CharGen a.out