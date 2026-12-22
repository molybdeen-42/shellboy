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
	cpu_generic_dec_8bit(&cpu_registers.b);
}

void cpu_dec_c() { // Decrement C register
	cpu_generic_dec_8bit(&cpu_registers.c);
}

void cpu_dec_d() { // Decrement D register
	cpu_generic_dec_8bit(&cpu_registers.d);
}

void cpu_dec_e() { // Decrement E register
	cpu_generic_dec_8bit(&cpu_registers.e);
}

void cpu_dec_h() { // Decrement H register
	cpu_generic_dec_8bit(&cpu_registers.h);
}

void cpu_dec_l() { // Decrement L register
	cpu_generic_dec_8bit(&cpu_registers.l);
}

void cpu_dec_a() { // Decrement A register
	cpu_generic_dec_8bit(&cpu_registers.a);
}

// DEC **
void cpu_dec_bc() { // Decrement BC register
	cpu_generic_dec_16bit(&cpu_registers.bc);
}

void cpu_dec_de() { // Decrement DE register
	cpu_generic_dec_16bit(&cpu_registers.de);
}

void cpu_dec_hl() { // Decrement HL register
	cpu_generic_dec_16bit(&cpu_registers.hl);
}

void cpu_dec_sp() { // Decrement DE register
	cpu_generic_dec_16bit(&cpu_registers.sp);
}

// INC *
void cpu_inc_b() { // Increment B register
	cpu_generic_inc_8bit(&cpu_registers.b);
}

void cpu_inc_c() { // Increment C register
	cpu_generic_inc_8bit(&cpu_registers.c);
}

void cpu_inc_d() { // Increment D register
	cpu_generic_inc_8bit(&cpu_registers.d);
}

void cpu_inc_e() { // Increment E register
	cpu_generic_inc_8bit(&cpu_registers.e);
}

void cpu_inc_h() { // Increment H register
	cpu_generic_inc_8bit(&cpu_registers.h);
}

void cpu_inc_l() { // Increment L register
	cpu_generic_inc_8bit(&cpu_registers.l);
}

void cpu_inc_a() { // Increment A register
	cpu_generic_inc_8bit(&cpu_registers.a);
}

// INC **
void cpu_inc_bc() { // Increment BC register
	cpu_generic_inc_16bit(&cpu_registers.bc);
}

void cpu_inc_de() { // Increment DE register
	cpu_generic_inc_16bit(&cpu_registers.de);
}

void cpu_inc_hl() { // Increment HL register
	cpu_generic_inc_16bit(&cpu_registers.hl);
}

void cpu_inc_sp() { // Increment SP register
	cpu_generic_inc_16bit(&cpu_registers.sp);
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

// LD **,*
void cpu_ld_bc_a() { // Load value in register A to register BC
	cpu_generic_ld_ptr8(&cpu_registers.bc, &cpu_registers.a);
}

void cpu_ld_de_a() { // Load value in register A to register DE
	cpu_generic_ld_ptr8(&cpu_registers.de, &cpu_registers.a);
}

void cpu_ld_hl_a() { // Load value in register A to register HL
	cpu_generic_ld_ptr8(&cpu_registers.hl, &cpu_registers.a);
}

void cpu_ld_hl_b() { // Load value in register B to register HL
	cpu_generic_ld_ptr8(&cpu_registers.hl, &cpu_registers.b);
}

void cpu_ld_hl_c() { // Load value in register C to register HL
	cpu_generic_ld_ptr8(&cpu_registers.hl, &cpu_registers.c);
}

void cpu_ld_hl_d() { // Load value in register D to register HL
	cpu_generic_ld_ptr8(&cpu_registers.hl, &cpu_registers.d);
}

void cpu_ld_hl_e() { // Load value in register E to register HL
	cpu_generic_ld_ptr8(&cpu_registers.hl, &cpu_registers.e);
}

void cpu_ld_hl_h() { // Load value in register H to register HL
	cpu_generic_ld_ptr8(&cpu_registers.hl, &cpu_registers.h);
}

void cpu_ld_hl_l() { // Load value in register L to register HL
	cpu_generic_ld_ptr8(&cpu_registers.hl, &cpu_registers.l);
}

// LD *,**

void cpu_ld_a_bc() { // Load value from address in BC to register A
	cpu_generic_ld_ptr16(&cpu_registers.a, &cpu_registers.bc);
}

void cpu_ld_a_de() { // Load value from address in DE to register A
	cpu_generic_ld_ptr16(&cpu_registers.a, &cpu_registers.de);
}

void cpu_ld_b_hl() { // Load value from address in HL to register B
	cpu_generic_ld_ptr16(&cpu_registers.b, &cpu_registers.hl);
}

void cpu_ld_c_hl() { // Load value from address in HL to register C
	cpu_generic_ld_ptr16(&cpu_registers.c, &cpu_registers.hl);
}

void cpu_ld_d_hl() { // Load value from address in HL to register D
	cpu_generic_ld_ptr16(&cpu_registers.d, &cpu_registers.hl);
}

void cpu_ld_e_hl() { // Load value from address in HL to register E
	cpu_generic_ld_ptr16(&cpu_registers.e, &cpu_registers.hl);
}

void cpu_ld_h_hl() { // Load value from address in HL to register H
	cpu_generic_ld_ptr16(&cpu_registers.h, &cpu_registers.hl);
}

void cpu_ld_l_hl() { // Load value from address in HL to register L
	cpu_generic_ld_ptr16(&cpu_registers.l, &cpu_registers.hl);
}

void cpu_ld_a_hl() { // Load value from address in HL to register A
	cpu_generic_ld_ptr16(&cpu_registers.a, &cpu_registers.hl);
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

// LD *,*
void cpu_ld_b_b() { // Load register B to register B
	core_advance_cpu_clocks(4);
}

void cpu_ld_b_c() { // Load register C to register B
	cpu_generic_ld_u8_u8(&cpu_registers.b, &cpu_registers.c);
}

void cpu_ld_b_d() { // Load register D to register B
	cpu_generic_ld_u8_u8(&cpu_registers.b, &cpu_registers.d);
}

void cpu_ld_b_e() { // Load register E to register B
	cpu_generic_ld_u8_u8(&cpu_registers.b, &cpu_registers.e);
}

void cpu_ld_b_h() { // Load register H to register B
	cpu_generic_ld_u8_u8(&cpu_registers.b, &cpu_registers.h);
}

void cpu_ld_b_l() { // Load register L to register B
	cpu_generic_ld_u8_u8(&cpu_registers.b, &cpu_registers.l);
}

void cpu_ld_b_a() { // Load register A to register B
	cpu_generic_ld_u8_u8(&cpu_registers.b, &cpu_registers.a);
}

void cpu_ld_c_b() { // Load register B to register C
	cpu_generic_ld_u8_u8(&cpu_registers.c, &cpu_registers.b);
}

void cpu_ld_c_c() { // Load register C to register C
	core_advance_cpu_clocks(4);
}

void cpu_ld_c_d() { // Load register D to register C
	cpu_generic_ld_u8_u8(&cpu_registers.c, &cpu_registers.d);
}

void cpu_ld_c_e() { // Load register E to register C
	cpu_generic_ld_u8_u8(&cpu_registers.c, &cpu_registers.e);
}

void cpu_ld_c_h() { // Load register H to register C
	cpu_generic_ld_u8_u8(&cpu_registers.c, &cpu_registers.h);
}

void cpu_ld_c_l() { // Load register L to register C
	cpu_generic_ld_u8_u8(&cpu_registers.c, &cpu_registers.l);
}

void cpu_ld_c_a() { // Load register A to register C
	cpu_generic_ld_u8_u8(&cpu_registers.c, &cpu_registers.a);
}

void cpu_ld_d_b() { // Load register B to register D
	cpu_generic_ld_u8_u8(&cpu_registers.d, &cpu_registers.b);
}

void cpu_ld_d_c() { // Load register C to register D
	cpu_generic_ld_u8_u8(&cpu_registers.d, &cpu_registers.c);
}

void cpu_ld_d_d() { // Load register D to register D
	core_advance_cpu_clocks(4);
}

void cpu_ld_d_e() { // Load register E to register D
	cpu_generic_ld_u8_u8(&cpu_registers.d, &cpu_registers.e);
}

void cpu_ld_d_h() { // Load register H to register D
	cpu_generic_ld_u8_u8(&cpu_registers.d, &cpu_registers.h);
}

void cpu_ld_d_l() { // Load register L to register D
	cpu_generic_ld_u8_u8(&cpu_registers.d, &cpu_registers.l);
}

void cpu_ld_d_a() { // Load register A to register D
	cpu_generic_ld_u8_u8(&cpu_registers.d, &cpu_registers.a);
}

void cpu_ld_e_b() { // Load register B to register E
	cpu_generic_ld_u8_u8(&cpu_registers.e, &cpu_registers.b);
}

void cpu_ld_e_c() { // Load register C to register E
	cpu_generic_ld_u8_u8(&cpu_registers.e, &cpu_registers.c);
}

void cpu_ld_e_d() { // Load register D to register E
	cpu_generic_ld_u8_u8(&cpu_registers.e, &cpu_registers.d);
}

void cpu_ld_e_e() { // Load register E to register E
	core_advance_cpu_clocks(4);
}

void cpu_ld_e_h() { // Load register H to register E
	cpu_generic_ld_u8_u8(&cpu_registers.e, &cpu_registers.h);
}

void cpu_ld_e_l() { // Load register L to register E
	cpu_generic_ld_u8_u8(&cpu_registers.e, &cpu_registers.l);
}

void cpu_ld_e_a() { // Load register A to register E
	cpu_generic_ld_u8_u8(&cpu_registers.e, &cpu_registers.a);
}

void cpu_ld_h_b() { // Load register B to register H
	cpu_generic_ld_u8_u8(&cpu_registers.h, &cpu_registers.b);
}

void cpu_ld_h_c() { // Load register C to register H
	cpu_generic_ld_u8_u8(&cpu_registers.h, &cpu_registers.c);
}

void cpu_ld_h_d() { // Load register D to register H
	cpu_generic_ld_u8_u8(&cpu_registers.h, &cpu_registers.d);
}

void cpu_ld_h_e() { // Load register E to register H
	cpu_generic_ld_u8_u8(&cpu_registers.h, &cpu_registers.e);
}

void cpu_ld_h_h() { // Load register H to register H
	core_advance_cpu_clocks(4);
}

void cpu_ld_h_l() { // Load register L to register H
	cpu_generic_ld_u8_u8(&cpu_registers.h, &cpu_registers.l);
}

void cpu_ld_h_a() { // Load register A to register H
	cpu_generic_ld_u8_u8(&cpu_registers.h, &cpu_registers.a);
}

void cpu_ld_l_b() { // Load register B to register L
	cpu_generic_ld_u8_u8(&cpu_registers.l, &cpu_registers.b);
}

void cpu_ld_l_c() { // Load register C to register L
	cpu_generic_ld_u8_u8(&cpu_registers.l, &cpu_registers.c);
}

void cpu_ld_l_d() { // Load register D to register L
	cpu_generic_ld_u8_u8(&cpu_registers.l, &cpu_registers.d);
}

void cpu_ld_l_e() { // Load register E to register L
	cpu_generic_ld_u8_u8(&cpu_registers.l, &cpu_registers.e);
}

void cpu_ld_l_h() { // Load register H to register L
	cpu_generic_ld_u8_u8(&cpu_registers.l, &cpu_registers.h);
}

void cpu_ld_l_l() { // Load register L to register L
	core_advance_cpu_clocks(4);
}

void cpu_ld_l_a() { // Load register A to register L
	cpu_generic_ld_u8_u8(&cpu_registers.l, &cpu_registers.a);
}

void cpu_ld_a_b() { // Load register B to register A
	cpu_generic_ld_u8_u8(&cpu_registers.a, &cpu_registers.b);
}

void cpu_ld_a_c() { // Load register C to register A
	cpu_generic_ld_u8_u8(&cpu_registers.a, &cpu_registers.c);
}

void cpu_ld_a_d() { // Load register D to register A
	cpu_generic_ld_u8_u8(&cpu_registers.a, &cpu_registers.d);
}

void cpu_ld_a_e() { // Load register E to register A
	cpu_generic_ld_u8_u8(&cpu_registers.a, &cpu_registers.e);
}

void cpu_ld_a_h() { // Load register H to register A
	cpu_generic_ld_u8_u8(&cpu_registers.a, &cpu_registers.h);
}

void cpu_ld_a_l() { // Load register L to register A
	cpu_generic_ld_u8_u8(&cpu_registers.a, &cpu_registers.l);
}

void cpu_ld_a_a() { // Load register A to register A
	core_advance_cpu_clocks(4);
}

// ADD HL,**
void cpu_add_hl_bc() { // Add BC register to HL register
	cpu_generic_add_hl_u16(&cpu_registers.bc);
}

void cpu_add_hl_de() { // Add DE register to HL register
	cpu_generic_add_hl_u16(&cpu_registers.de);
}

void cpu_add_hl_sp() { // Add SP register to HL register
	cpu_generic_add_hl_u16(&cpu_registers.sp);
}

// ADD A,*
void cpu_add_a_b() { // Add the B register to the A register
	cpu_generic_add_a_u8(&cpu_registers.b);
}

void cpu_add_a_c() { // Add the C register to the A register
	cpu_generic_add_a_u8(&cpu_registers.c);
}

void cpu_add_a_d() { // Add the D register to the A register
	cpu_generic_add_a_u8(&cpu_registers.d);
}

void cpu_add_a_e() { // Add the E register to the A register
	cpu_generic_add_a_u8(&cpu_registers.e);
}

void cpu_add_a_h() { // Add the H register to the A register
	cpu_generic_add_a_u8(&cpu_registers.h);
}

void cpu_add_a_l() { // Add the L register to the A register
	cpu_generic_add_a_u8(&cpu_registers.l);
}

// ADC A,*
void cpu_adc_a_b() { // Adds the B register to the A register with CARRY
	cpu_generic_adc_a_u8(&cpu_registers.b);
}

void cpu_adc_a_c() { // Adds the C register to the A register with CARRY
	cpu_generic_adc_a_u8(&cpu_registers.c);
}

void cpu_adc_a_d() { // Adds the D register to the A register with CARRY
	cpu_generic_adc_a_u8(&cpu_registers.d);
}

void cpu_adc_a_e() { // Adds the E register to the A register with CARRY
	cpu_generic_adc_a_u8(&cpu_registers.e);
}

void cpu_adc_a_h() { // Adds the H register to the A register with CARRY
	cpu_generic_adc_a_u8(&cpu_registers.h);
}

void cpu_adc_a_l() { // Adds the L register to the A register with CARRY
	cpu_generic_adc_a_u8(&cpu_registers.l);
}

// SUB A,*
void cpu_sub_a_b() { // Subtracts the B register from the A register
	cpu_generic_sub_a_u8(&cpu_registers.b);
}

void cpu_sub_a_c() { // Subtracts the C register from the A register
	cpu_generic_sub_a_u8(&cpu_registers.c);
}

void cpu_sub_a_d() { // Subtracts the D register from the A register
	cpu_generic_sub_a_u8(&cpu_registers.d);
}

void cpu_sub_a_e() { // Subtracts the E register from the A register
	cpu_generic_sub_a_u8(&cpu_registers.e);
}

void cpu_sub_a_h() { // Subtracts the H register from the A register
	cpu_generic_sub_a_u8(&cpu_registers.h);
}

void cpu_sub_a_l() { // Subtracts the L register from the A register
	cpu_generic_sub_a_u8(&cpu_registers.l);
}

// SBC A,*
void cpu_sbc_a_b() { // Subtracts the B register from thew A register with CARRY
	cpu_generic_sbc_a_u8(&cpu_registers.b);
}

void cpu_sbc_a_c() { // Subtracts the C register from thew A register with CARRY
	cpu_generic_sbc_a_u8(&cpu_registers.c);
}

void cpu_sbc_a_d() { // Subtracts the D register from thew A register with CARRY
	cpu_generic_sbc_a_u8(&cpu_registers.d);
}

void cpu_sbc_a_e() { // Subtracts the E register from thew A register with CARRY
	cpu_generic_sbc_a_u8(&cpu_registers.e);
}

void cpu_sbc_a_h() { // Subtracts the H register from thew A register with CARRY
	cpu_generic_sbc_a_u8(&cpu_registers.h);
}

void cpu_sbc_a_l() { // Subtracts the L register from thew A register with CARRY
	cpu_generic_sbc_a_u8(&cpu_registers.l);
}

// AND A,*

void cpu_and_a_b() { // Bitwise AND of register A and register B
	cpu_generic_and_a_u8(&cpu_registers.b);
}

void cpu_and_a_c() { // Bitwise AND of register A and register C
	cpu_generic_and_a_u8(&cpu_registers.c);
}

void cpu_and_a_d() { // Bitwise AND of register A and register D
	cpu_generic_and_a_u8(&cpu_registers.d);
}

void cpu_and_a_e() { // Bitwise AND of register A and register E
	cpu_generic_and_a_u8(&cpu_registers.e);
}

void cpu_and_a_h() { // Bitwise AND of register A and register H
	cpu_generic_and_a_u8(&cpu_registers.h);
}

void cpu_and_a_l() { // Bitwise AND of register A and register L
	cpu_generic_and_a_u8(&cpu_registers.l);
}

// XOR A,*
void cpu_xor_a_b() { // XOR of register A and register B
	cpu_generic_xor_a_u8(&cpu_registers.b);
}

void cpu_xor_a_c() { // XOR of register A and register C
	cpu_generic_xor_a_u8(&cpu_registers.c);
}

void cpu_xor_a_d() { // XOR of register A and register D
	cpu_generic_xor_a_u8(&cpu_registers.d);
}

void cpu_xor_a_e() { // XOR of register A and register E
	cpu_generic_xor_a_u8(&cpu_registers.e);
}

void cpu_xor_a_h() { // XOR of register A and register H
	cpu_generic_xor_a_u8(&cpu_registers.h);
}

void cpu_xor_a_l() { // XOR of register A and register L
	cpu_generic_xor_a_u8(&cpu_registers.l);
}

// OR A,*
void cpu_or_a_b() { // OR of register A and register B
	cpu_generic_xor_a_u8(&cpu_registers.b);
}

void cpu_or_a_c() { // OR of register A and register C
	cpu_generic_xor_a_u8(&cpu_registers.c);
}

void cpu_or_a_d() { // OR of register A and register D
	cpu_generic_xor_a_u8(&cpu_registers.d);
}

void cpu_or_a_e() { // OR of register A and register E
	cpu_generic_xor_a_u8(&cpu_registers.e);
}

void cpu_or_a_h() { // OR of register A and register H
	cpu_generic_xor_a_u8(&cpu_registers.h);
}

void cpu_or_a_l() { // OR of register A and register L
	cpu_generic_xor_a_u8(&cpu_registers.l);
}

// CP A,*
void cpu_cp_a_b() { // Comparison of register A and register B
	cpu_generic_cp_a_u8(&cpu_registers.b);
}

void cpu_cp_a_c() { // Comparison of register A and register C
	cpu_generic_cp_a_u8(&cpu_registers.c);
}

void cpu_cp_a_d() { // Comparison of register A and register D
	cpu_generic_cp_a_u8(&cpu_registers.d);
}

void cpu_cp_a_e() { // Comparison of register A and register E
	cpu_generic_cp_a_u8(&cpu_registers.e);
}

void cpu_cp_a_h() { // Comparison of register A and register H
	cpu_generic_cp_a_u8(&cpu_registers.h);
}

void cpu_cp_a_l() { // Comparison of register A and register L
	cpu_generic_cp_a_u8(&cpu_registers.l);
}

// RST **

void cpu_rst_00() { // Reset
	cpu_generic_rst_u16(0x0000);
}

void cpu_rst_08() { // Reset
	cpu_generic_rst_u16(0x0008);
}

void cpu_rst_10() { // Reset
	cpu_generic_rst_u16(0x0010);
}

void cpu_rst_18() { // Reset
	cpu_generic_rst_u16(0x0018);
}

void cpu_rst_20() { // Reset
	cpu_generic_rst_u16(0x0020);
}

void cpu_rst_28() { // Reset
	cpu_generic_rst_u16(0x0028);
}

void cpu_rst_30() { // Reset
	cpu_generic_rst_u16(0x0030);
}

void cpu_rst_38() { // Reset
	cpu_generic_rst_u16(0x0038);
}

// PUSH **
void cpu_push_bc() { // Push register BC to stack
	cpu_generic_push_u16(&cpu_registers.b, &cpu_registers.c);
}

void cpu_push_de() { // Push register DE to stack
	cpu_generic_push_u16(&cpu_registers.d, &cpu_registers.e);
}

void cpu_push_hl() { // Push register HL to stack
	cpu_generic_push_u16(&cpu_registers.h, &cpu_registers.l);
}

void cpu_push_af() { // Push register AF to stack
	cpu_generic_push_u16(&cpu_registers.a, &cpu_registers.f);
}

// POP **
void cpu_pop_bc() { // Pop stack and store in register BC
	cpu_generic_pop_u16(&cpu_registers.b, &cpu_registers.c);
}

void cpu_pop_de() { // Pop stack and store in register DE
	cpu_generic_pop_u16(&cpu_registers.d, &cpu_registers.e);
}

void cpu_pop_hl() { // Pop stack and store in register HL
	cpu_generic_pop_u16(&cpu_registers.h, &cpu_registers.l);
}

void cpu_pop_af() { // Pop stack and store in register AF
	cpu_generic_pop_u16(&cpu_registers.a, &cpu_registers.f);
}

// CALL Conditional
void cpu_call_conditional_nz() { // Call is ZERO flag is not set
	cpu_generic_call_conditional(GET_FLAG_ZERO == 0);
}

void cpu_call_conditional_z() { // Call if ZERO flag is set
	cpu_generic_call_conditional(GET_FLAG_ZERO == 1);
}

void cpu_call_conditional_nc() { // Call if CARRY flag is not set
	cpu_generic_call_conditional(GET_FLAG_CARRY == 0);
}

void cpu_call_conditional_c() { // Call if CARRY flag is set
	cpu_generic_call_conditional(GET_FLAG_CARRY == 1);
}

// RET Conditional
void cpu_ret_conditional_nz() { // Return if ZERO flag is not set
	cpu_generic_ret_conditional(GET_FLAG_ZERO == 0);
}

void cpu_ret_conditional_z() { // Return if ZERO flag is set
	cpu_generic_ret_conditional(GET_FLAG_ZERO == 1);
}

void cpu_ret_conditional_nc() { // Return if CARRY flag is not set
	cpu_generic_ret_conditional(GET_FLAG_CARRY == 0);
}

void cpu_ret_conditional_c() { // Return if CARRY flag is set
	cpu_generic_ret_conditional(GET_FLAG_CARRY == 1);
}

// JP Conditional
void cpu_jp_conditional_nz() { // Conditional jump if ZERO flag is not set
	cpu_generic_jp_conditional(GET_FLAG_ZERO == 0);
}

void cpu_jp_conditional_z() { // Conditional jump if ZERO flag is set
	cpu_generic_jp_conditional(GET_FLAG_ZERO == 1);
}

void cpu_jp_conditional_nc() { // Conditional jump if CARRY flag is not set
	cpu_generic_jp_conditional(GET_FLAG_CARRY == 0);
}

void cpu_jp_conditional_c() { // Conditional jump if CARRY flag is set
	cpu_generic_jp_conditional(GET_FLAG_CARRY == 1);
}

// JR Conditional
void cpu_jr_conditional_nz() { // Conditional relative jump if ZERO flag is not
			       // set
	cpu_generic_jr_conditional(GET_FLAG_ZERO == 0);
}

void cpu_jr_conditional_z() { // Conditional relative jump if ZERO flag is set
	cpu_generic_jr_conditional(GET_FLAG_ZERO == 1);
}

void cpu_jr_conditional_nc() { // Conditional relative jump if CARRY flag is not
			       // set
	cpu_generic_jr_conditional(GET_FLAG_CARRY == 0);
}

void cpu_jr_conditional_c() { // Conditional relative jump if CARRY flag is set
	cpu_generic_jr_conditional(GET_FLAG_CARRY == 1);
}

// LD (HL-),A
void cpu_ldd_hl_a() { // Load register A to register HL and decrement
	printf("[+] Executing LD (HL-),A\n");

	core_advance_cpu_clocks(4);

	memory_bus_write(cpu_registers.hl, cpu_registers.a);
	cpu_registers.hl = (cpu_registers.hl - 1) & 0xFFFF;

	core_advance_cpu_clocks(4);
}
