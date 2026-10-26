#include "cartridge.h"

int main(int argc, char *argv[]) { // Usage: ./cartridge_test "path_to_rom"
	cartridge_load(argv[1]);
	cartridge_debug_info();

	return 0;
}
