sb: main.o rom/cartridge.o cpu/cpu.o cpu/cpu_instructions.o
	gcc main.o rom/cartridge.o cpu/cpu.o cpu/cpu_instructions.o -o sb

main.o: main.c cpu/cpu.h rom/cartridge.h
	gcc -c main.c

rom/cartridge.o: rom/cartridge.c rom/cartridge.h
	gcc -c rom/cartridge.c -o $@

cpu/cpu.o: cpu/cpu.c cpu/cpu.h cpu/cpu_instructions.h
	gcc -c cpu/cpu.c -o $@

cpu/cpu_instructions.o: cpu/cpu_instructions.c cpu/cpu_instructions.h
	gcc -c cpu/cpu_instructions.c -o $@
