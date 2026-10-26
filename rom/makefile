cartridge_test: main.o cartridge.o
	gcc main.o cartridge.o -o cartridge_test

main.o: main.c cartridge.h
	gcc -c main.c

cartridge.o: cartridge.c cartridge.h
	gcc -c cartridge.c
