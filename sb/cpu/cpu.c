#include "cpu.h"
#include "../emulator_core.h"
#include "cpu_generic.h"
#include "cpu_instructions.h"
#include "memory_bus.h"
#include <stdio.h>

struct gb_cpu_registers cpu_registers;
uint8_t cpu_current_opcode = 0;
uint32_t cpu_instruction_counter = 0;
void *cpu_current_instruction_execute = NULL;

void cpu_reset() { // After the boot ROM the registers have these values
	cpu_registers.af = 0x01B0;
	cpu_registers.bc = 0x0013;
	cpu_registers.de = 0x00D8;
	cpu_registers.hl = 0x014D;
	cpu_registers.sp = 0xFFFE;
	cpu_registers.pc = 0x0100;
}

void cpu_get_instruction() { // Read instruction from memory BUS
	cpu_current_opcode = memory_bus_read(cpu_registers.pc++);
	const struct gb_cpu_instruction instruction =
		gb_cpu_instructions[cpu_current_opcode];
	cpu_current_instruction_execute = instruction.execute;
}

bool cpu_execute_instruction() { // Execute instruction that was most recently
				 // read
	if (!cpu_current_instruction_execute) {
		const struct gb_cpu_instruction instruction =
			gb_cpu_instructions[cpu_current_opcode];
		const uint8_t pchi = ((cpu_registers.pc - 1) & 0xFF00) >> 8;
		const uint8_t pclo = ((cpu_registers.pc - 1) & 0xFF);

		printf("[!] Unknown instruction 0x%.2X at %.2X%.2X (%s), count "
		       "%i\n",
		       cpu_current_opcode, pchi, pclo, instruction.disassembly,
		       cpu_instruction_counter);

		return false;
	}

	// Execute the opcode
	((cpu_execute_opcode)cpu_current_instruction_execute)();

	return true;
}

// NOP
void cpu_noop() { // No operation
	printf("[+] Executing NOP\n");

	core_advance_cpu_clocks(4);
}

// JP u16
void cpu_jp_u16() { // Unconditional jump to u16 address
	printf("[+] Executing JP u16\n");

	core_advance_cpu_clocks(4);

	// Store the first following opcode, for example 0x42 as 0x0042
	uint32_t temp = (uint32_t)memory_bus_read(cpu_registers.pc++);
	cpu_registers.pc &= 0xFFFF;

	core_advance_cpu_clocks(4);

	// Add in the second opcode, for example 0xAF as 0xAF00 and bitwise OR
	// with 0x0042 to get 0xAF42
	temp |= ((uint32_t)memory_bus_read(cpu_registers.pc++) << 8);
	cpu_registers.pc &= 0xFFFF;

	core_advance_cpu_clocks(4);

	// Set the program counter register to the jump address
	cpu_registers.pc = temp;

	core_advance_cpu_clocks(4);
}

// XOR *,*
void cpu_xor_a_a() { // XOR the A register with the A register
	printf("[+] Executing XOR A,A\n");
	cpu_registers.a ^= cpu_registers.a;

	// Setting flags
	SET_FLAG_ZERO(1);
	SET_FLAG_SUBTRACT(0);
	SET_FLAG_HALF_CARRY(0);
	SET_FLAG_CARRY(0);
	core_advance_cpu_clocks(4);
}

// DEC *
void cpu_dec_b() { // Decrement B register
	cpu_generic_dec(&cpu_registers.b);
}

void cpu_dec_c() { // Decrement C register
	cpu_generic_dec(&cpu_registers.c);
}

void cpu_dec_d() { // Decrement D register
	cpu_generic_dec(&cpu_registers.d);
}

void cpu_dec_e() { // Decrement E register
	cpu_generic_dec(&cpu_registers.e);
}

void cpu_dec_h() { // Decrement H register
	cpu_generic_dec(&cpu_registers.h);
}

void cpu_dec_l() { // Decrement L register
	cpu_generic_dec(&cpu_registers.l);
}

void cpu_dec_a() { // Decrement A register
	cpu_generic_dec(&cpu_registers.a);
}

// LD *,u8
void cpu_ld_b_u8() { // Load 8bit value to register B
	cpu_generic_ld_u8(&cpu_registers.b);
}

void cpu_ld_c_u8() { // Load 8bit value to register C
	cpu_generic_ld_u8(&cpu_registers.c);
}

void cpu_ld_d_u8() { // Load 8bit value to register D
	cpu_generic_ld_u8(&cpu_registers.d);
}

void cpu_ld_e_u8() { // Load 8bit value to register E
	cpu_generic_ld_u8(&cpu_registers.e);
}

void cpu_ld_h_u8() { // Load 8bit value to register H
	cpu_generic_ld_u8(&cpu_registers.h);
}

void cpu_ld_l_u8() { // Load 8bit value to register L
	cpu_generic_ld_u8(&cpu_registers.l);
}

void cpu_ld_a_u8() { // Load 8bit value to register A
	cpu_generic_ld_u8(&cpu_registers.a);
}

// LD *,u16
void cpu_ld_bc_u16() { // Load 16bit value to register BC
	cpu_generic_ld_u16(&cpu_registers.b, &cpu_registers.c);
}

void cpu_ld_de_u16() { // Load 16bit value to register DE
	cpu_generic_ld_u16(&cpu_registers.d, &cpu_registers.e);
}

void cpu_ld_hl_u16() { // Load 16bit value to register HL
	cpu_generic_ld_u16(&cpu_registers.h, &cpu_registers.l);
}

void cpu_ld_sp_u16() { // Load 16bit value to register SP
	cpu_generic_ld_u16(&cpu_registers.s, &cpu_registers.p);
}

// LDD *,*
void cpu_ldd_hl_a() { // Load register A to register HL and decrement
	printf("[+] Executing LD (HL-),A\n");

	core_advance_cpu_clocks(4);

	memory_bus_write(cpu_registers.hl, cpu_registers.a);
	cpu_registers.hl = (cpu_registers.hl - 1) & 0xFFFF;

	core_advance_cpu_clocks(4);
}
