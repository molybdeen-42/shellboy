#include "rom/cartridge.h"
#include "cpu/cpu.h"
#include <stdio.h>

int main(int argc, char *argv[]) { // Usage: ./sb "path_to_rom"
	if (argc < 1) {
		printf("[!] No arguments specified. Usage: ./sb \"path/to/rom\"");
	}

	cartridge_load(argv[1]);
	cartridge_debug_info();

	cpu_reset();
	cpu_get_instruction();
	cpu_execute_instruction();

	return 0;
}
