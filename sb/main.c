#include <stdio.h>
#include "emulator_core.h"

int main(int argc, char *argv[]) { // Usage: ./sb "path_to_rom"
	if (argc < 1) {
		printf("[!] No arguments specified. Usage: ./sb \"path/to/rom\"\n");
	}

	core_initialize(argv[1]);

	core_run();

	return 0;
}
