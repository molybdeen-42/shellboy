#include "emulator_core.h"
#include "cpu/cpu.h"
#include "rom/cartridge.h"
#include <stdio.h>
#include <stdlib.h>

uint32_t core_clock_counter = 0;
bool core_quit_requested = false;

int core_initialize(const char *game_path) {
	if (cartridge_load(game_path) != 0) {
		printf("[!] Cartridge could not be loaded\n");
		exit(1);
	}

	printf("\nDebug info:\n");
	cartridge_debug_info();
	printf("\n");

	return 0;
}

void core_run() {
	cpu_reset();

	while (!core_quit_requested) {
		cpu_get_instruction();

		if (!cpu_execute_instruction()) {
			core_quit_requested = true;
		}
	}
}

void core_shutdown() {}

void core_advance_cpu_clocks(uint8_t clocks) { core_clock_counter += clocks; }
