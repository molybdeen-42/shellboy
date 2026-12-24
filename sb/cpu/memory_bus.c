#include "memory_bus.h"
#include "../rom/cartridge.h"

uint8_t memory[MEMORY_SIZE];

uint8_t memory_bus_read(const uint16_t address) {
	return cartridge_data[address];
}

void memory_bus_write(const uint16_t address, const uint8_t value) {
	// TODO: Implement memory bus write
}
