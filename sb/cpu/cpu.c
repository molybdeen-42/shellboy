#include "cpu.h"
#include "../rom/cartridge.h"
#include "cpu_instructions.h"
#include <stdio.h>
#include <stdlib.h>

struct gb_cpu_registers cpu_registers;
uint8_t cpu_current_opcode = 0;
uint32_t cpu_instruction_counter = 0;
void *cpu_current_instruction_execute = NULL;

void cpu_reset() {
	// After the boot ROM the registers have these values
	cpu_registers.af = 0x01B0;
	cpu_registers.bc = 0x0013;
	cpu_registers.de = 0x00D8;
	cpu_registers.hl = 0x014D;
	cpu_registers.sp = 0xFFFE;
	cpu_registers.pc = 0x0100;
}

void cpu_get_instruction() {
	// Read instruction from memory BUS

	cpu_current_opcode = cartridge_data[cpu_registers.pc++];
	const struct gb_cpu_instruction instruction =
		gb_cpu_instructions[cpu_current_opcode];
	cpu_current_instruction_execute = instruction.execute;
}

void cpu_execute_instruction() {
	if (!cpu_current_instruction_execute) {
		const struct gb_cpu_instruction instruction =
			gb_cpu_instructions[cpu_current_opcode];
		const uint8_t pchi = ((cpu_registers.pc - 1) & 0xFF00) >> 8;
		const uint8_t pclo = ((cpu_registers.pc - 1) & 0xFF);

		printf("[!] Unknown instruction at %.2X%.2X (%s), count %i\n",
		       pchi, pclo, instruction.disassembly,
		       cpu_instruction_counter);

		return;
	}

	// Execute the opcode
	((cpu_execute_opcode)cpu_current_instruction_execute)();
}
