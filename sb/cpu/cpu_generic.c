#include "cpu_generic.h"
#include "../emulator_core.h"
#include "memory_bus.h"
#include "cpu.h"
#include <stdio.h>

void cpu_generic_dec(uint8_t *register_8bit) { // Generic 8bit register decrement
	printf("[+] Executing DEC\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(1);
	SET_FLAG_HALF_CARRY((*register_8bit & 0x0F) == 0x00);

	*register_8bit = (*register_8bit - 1) & 0xFF;

	SET_FLAG_ZERO(*register_8bit == 0x00);
}

void cpu_generic_ld_u8(uint8_t *register_8bit) { // Generic 8bit load to register
	printf("[+] Executing LD *,u8\n");
	core_advance_cpu_clocks(4);

	*register_8bit = memory_bus_read(cpu_registers.pc++);

	core_advance_cpu_clocks(4);
}

void cpu_generic_ld_u16(uint8_t *register_high, uint8_t *register_low) { // Generic 16bit load to register
	printf("[+] Executing LD *,u16\n");
	core_advance_cpu_clocks(4);

	*register_low = memory_bus_read(cpu_registers.pc++);

	core_advance_cpu_clocks(4);

	*register_high = memory_bus_read(cpu_registers.pc++);

	core_advance_cpu_clocks(4);
}
