sb: main.o rom/cartridge.o cpu/cpu.o cpu/cpu_instructions.o emulator_core.o cpu/memory_bus.o cpu/cpu_generic.o
	gcc main.o rom/cartridge.o cpu/cpu.o cpu/cpu_instructions.o cpu/memory_bus.o cpu/cpu_generic.o emulator_core.o -o sb

main.o: main.c emulator_core.h
	gcc -c main.c

emulator_core.o: emulator_core.c emulator_core.h cpu/cpu.h rom/cartridge.h
	gcc -c emulator_core.c

rom/cartridge.o: rom/cartridge.c rom/cartridge.h
	gcc -c rom/cartridge.c -o $@

cpu/cpu.o: cpu/cpu.c cpu/cpu.h cpu/cpu_instructions.h cpu/memory_bus.h emulator_core.h cpu/cpu_generic.h
	gcc -c cpu/cpu.c -o $@

cpu/cpu_instructions.o: cpu/cpu_instructions.c cpu/cpu_instructions.h cpu/cpu.h
	gcc -c cpu/cpu_instructions.c -o $@

cpu/memory_bus.o: cpu/memory_bus.h rom/cartridge.h
	gcc -c cpu/memory_bus.c -o $@

cpu/cpu_generic.o: cpu/cpu_generic.h cpu/memory_bus.h emulator_core.h
	gcc -c cpu/cpu_generic.c -o $@
