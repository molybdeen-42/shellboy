#include <stdint.h>

struct gb_cpu_instruction {
	const char* disassembly;
	uint8_t operand_length;
	void* execute;
};

extern const struct gb_cpu_instruction gb_cpu_instructions[256];
