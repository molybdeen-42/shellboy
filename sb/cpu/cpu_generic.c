#include "cpu_generic.h"
#include "../emulator_core.h"
#include "cpu.h"
#include "memory_bus.h"
#include <stdio.h>

void cpu_generic_dec_8bit(
	uint8_t *register_8bit) { // Generic 8bit register decrement
	printf("[+] Executing DEC *\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(1);
	SET_FLAG_HALF_CARRY((*register_8bit & 0x0F) == 0x00);

	*register_8bit = (*register_8bit - 1) & 0xFF;

	SET_FLAG_ZERO(*register_8bit == 0x00);
}

void cpu_generic_dec_16bit(
	uint16_t *register_16bit) { // Generic 16bit register decrement
	printf("[+] Executing DEC **\n");
	core_advance_cpu_clocks(4);

	*register_16bit = (*register_16bit - 1) & 0xFFFF;

	core_advance_cpu_clocks(4);
}

void cpu_generic_inc_8bit(
	uint8_t *register_8bit) { // Generic 8bit register increment
	printf("[+] Executing INC *\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(0);
	SET_FLAG_HALF_CARRY((*register_8bit & 0x0F) == 0x0F);

	*register_8bit = (*register_8bit + 1) & 0xFF;

	SET_FLAG_ZERO(*register_8bit == 0x00);
}

void cpu_generic_inc_16bit(
	uint16_t *register_16bit) { // Generic 16bit register increment
	printf("[+] Executing INC **\n");
	core_advance_cpu_clocks(4);

	*register_16bit = (*register_16bit + 1) & 0xFFFF;

	core_advance_cpu_clocks(4);
}

void cpu_generic_ld_u8_u8(uint8_t *register_8bit_1, uint8_t *register_8bit_2) {
	printf("[+] Executing LD");
	core_advance_cpu_clocks(4);

	*register_8bit_1 = *register_8bit_2;
}

void cpu_generic_ld_u8(
	uint8_t *register_8bit) { // Generic 8bit load to register
	printf("[+] Executing LD *,u8\n");
	core_advance_cpu_clocks(4);

	*register_8bit = memory_bus_read(cpu_registers.pc++);

	core_advance_cpu_clocks(4);
}

void cpu_generic_ld_ptr8(
	uint16_t *register_16bit,
	uint8_t *register_8bit) { // Generic indirect load of 8bit register
				  // value to 16bit register address
	printf("[+] Executing LD **,*\n");
	core_advance_cpu_clocks(4);

	memory_bus_write(*register_16bit, *register_8bit);

	core_advance_cpu_clocks(4);
}

void cpu_generic_ld_ptr16(
	uint8_t *register_8bit,
	uint16_t *register_16bit) { // Generic indirect load of 16bit register
				    // address value to 8bit register
	printf("[+] Executing LD *,**\n");
	core_advance_cpu_clocks(4);

	*register_8bit = memory_bus_read(*register_16bit);

	core_advance_cpu_clocks(4);
}

void cpu_generic_ld_u16(
	uint8_t *register_high,
	uint8_t *register_low) { // Generic 16bit load to register
	printf("[+] Executing LD *,u16\n");
	core_advance_cpu_clocks(4);

	*register_low = memory_bus_read(cpu_registers.pc++);

	core_advance_cpu_clocks(4);

	*register_high = memory_bus_read(cpu_registers.pc++);

	core_advance_cpu_clocks(4);
}

void cpu_generic_add_hl_u16(
	uint16_t *register_16bit) { // Add 16bit register value to HL register
	printf("[+] Executing ADD HL,**\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(0);
	uint32_t temp = cpu_registers.hl + *register_16bit;

	SET_FLAG_CARRY(temp > 0x0000FFFF);
	SET_FLAG_HALF_CARRY(((cpu_registers.hl & 0x0FFF) +
			     (*register_16bit & 0x0FFF)) > 0x0FFF);

	cpu_registers.hl = temp & 0xFFFF;

	core_advance_cpu_clocks(4);
}

void cpu_generic_add_a_u8(uint8_t *register_8bit) { // Generic addition of 8bit
						    // register to register A
	printf("[+] Executing ADD A,*\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(0);

	uint16_t temp = cpu_registers.a + *register_8bit;
	SET_FLAG_ZERO((temp & 0x00FF) == 0x0000);
	SET_FLAG_HALF_CARRY(
		((cpu_registers.a & 0x0F) + (*register_8bit & 0x0F)) > 0x0F);
	SET_FLAG_CARRY(temp > 0x00FF);

	cpu_registers.a = temp & 0xFF;
}

void cpu_generic_adc_a_u8(
	uint8_t *register_8bit) { // Generic addition of 8bit register to
				  // register A with CARRY
	printf("[+] Executing ADC A,*\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(0);

	uint8_t carry = GET_FLAG_CARRY;
	uint16_t temp = cpu_registers.a + *register_8bit + carry;
	SET_FLAG_ZERO((temp & 0x00FF) == 0x00);
	SET_FLAG_HALF_CARRY(((cpu_registers.a & 0x0F) +
			     (*register_8bit & 0x0F) + carry) > 0x0F);
	SET_FLAG_CARRY(temp > 0x00FF);

	cpu_registers.a = temp & 0xFF;
}

void cpu_generic_sub_a_u8(
	uint8_t *register_8bit) { // Generic subtraction with 8bit register from
				  // register A
	printf("[+] Executing SUB A,*\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(1);

	uint16_t temp = (cpu_registers.a - *register_8bit) & 0xFFFF;
	SET_FLAG_ZERO((temp & 0x00FF) == 0x00);
	SET_FLAG_HALF_CARRY((cpu_registers.a & 0x0F) < (*register_8bit & 0x0F));
	SET_FLAG_CARRY(cpu_registers.a < *register_8bit);

	cpu_registers.a = temp & 0xFF;
}

void cpu_generic_sbc_a_u8(uint8_t *register_8bit) { // Generic subtraction with
						    // CARRY from accumulator
	printf("[+] Executing SBC A,*\n");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(1);

	uint8_t carry = GET_FLAG_CARRY;
	uint16_t temp = (cpu_registers.a - *register_8bit - carry) & 0xFFFF;
	SET_FLAG_ZERO((temp & 0x00FF) == 0x00);
	SET_FLAG_HALF_CARRY((cpu_registers.a & 0x0F) <
			    ((*register_8bit & 0x0F) + carry));
	SET_FLAG_CARRY(cpu_registers.a < *register_8bit + carry);

	cpu_registers.a = temp & 0xFF;
}

void cpu_generic_and_a_u8(uint8_t *register_8bit) { // Generic bitwise AND with
						    // A and 8bit register
	printf("[+] Executing AND A,*");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(0);
	SET_FLAG_HALF_CARRY(1);
	SET_FLAG_CARRY(0);

	cpu_registers.a &= *register_8bit;

	SET_FLAG_ZERO(cpu_registers.a == 0x00);
}

void cpu_generic_xor_a_u8(
	uint8_t *register_8bit) { // Generic XOR with A register
	printf("[+] Executing XOR A,*");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(0);
	SET_FLAG_HALF_CARRY(0);
	SET_FLAG_CARRY(0);

	cpu_registers.a ^= *register_8bit;

	SET_FLAG_ZERO(cpu_registers.a == 0x00);
}

void cpu_generic_or_a_u8(
	uint8_t *register_8bit) { // Generic OR with accumulator
	printf("[+] Executing OR A,*");
	core_advance_cpu_clocks(4);

	SET_FLAG_SUBTRACT(0);
	SET_FLAG_HALF_CARRY(0);
	SET_FLAG_CARRY(0);

	cpu_registers.a |= *register_8bit;

	SET_FLAG_ZERO(cpu_registers.a == 0x00);
}

void cpu_generic_cp_a_u8(uint8_t *register_8bit) { // Generic comparison of 8bit
						   // register with A register
	printf("[+] Executing CP A,*");
	core_advance_cpu_clocks(4);

	SET_FLAG_ZERO(cpu_registers.a == *register_8bit);
	SET_FLAG_SUBTRACT(1);
	SET_FLAG_HALF_CARRY((cpu_registers.a & 0x0F) < (*register_8bit & 0x0F));
	SET_FLAG_CARRY(cpu_registers.a < *register_8bit);
}

void cpu_generic_rst_u16(const uint16_t address) { // Generic reset
	printf("[+] Executing RST");
	core_advance_cpu_clocks(4);

	cpu_registers.sp--;
	cpu_registers.sp &= 0xFFFF;
	const uint8_t pc_high = (cpu_registers.pc & 0xFF00) >> 8;
	memory_bus_write(cpu_registers.pc, pc_high);

	core_advance_cpu_clocks(4);

	cpu_registers.sp--;
	cpu_registers.sp &= 0xFFFF;
	const uint8_t pc_low = cpu_registers.pc & 0x00FF;
	memory_bus_write(cpu_registers.sp, pc_low);

	core_advance_cpu_clocks(4);

	cpu_registers.pc = address;

	core_advance_cpu_clocks(4);
}

void cpu_generic_push_u16(uint8_t *register_high,
			  uint8_t *register_low) { // Pushes register onto stack
	printf("[+] Executing PUSH **");
	core_advance_cpu_clocks(4);

	cpu_registers.sp--;
	cpu_registers.sp &= 0xFFFF;
	memory_bus_write(cpu_registers.sp, *register_high);

	core_advance_cpu_clocks(4);

	cpu_registers.sp--;
	cpu_registers.sp &= 0xFFFF;

	core_advance_cpu_clocks(4);

	memory_bus_write(cpu_registers.sp, *register_low);

	core_advance_cpu_clocks(4);
}

void cpu_generic_pop_u16(uint8_t *register_high,
			 uint8_t *register_low) { // Pops from stack
	printf("[+] Executing POP **");
	core_advance_cpu_clocks(4);

	*register_low = memory_bus_read(cpu_registers.sp++);
	cpu_registers.sp &= 0xFFFF;

	core_advance_cpu_clocks(4);

	*register_high = memory_bus_read(cpu_registers.sp++);
	cpu_registers.sp &= 0xFFFF;

	core_advance_cpu_clocks(4);
}

void cpu_generic_call_conditional(
	const uint8_t condition) { // Generic conditional call
	printf("[+] Executing conditional CALL");
	core_advance_cpu_clocks(4);

	if (condition) {
		uint32_t temp = memory_bus_read(cpu_registers.pc++);

		core_advance_cpu_clocks(4);

		temp |= ((uint32_t)memory_bus_read(cpu_registers.pc++)) << 8;

		core_advance_cpu_clocks(4);

		cpu_registers.sp--;
		cpu_registers.sp &= 0xFFFF;
		const uint8_t pc_high = ((cpu_registers.pc & 0xFF00) >> 8);
		memory_bus_write(cpu_registers.sp--, pc_high);

		core_advance_cpu_clocks(4);

		cpu_registers.sp &= 0xFFFF;
		const uint8_t pc_low = (cpu_registers.pc & 0xFF);
		memory_bus_write(cpu_registers.sp, pc_low);
		cpu_registers.pc = temp;

		core_advance_cpu_clocks(4);
	} else {
		cpu_registers.pc++;
		cpu_registers.pc &= 0xFFFF;

		core_advance_cpu_clocks(4);

		cpu_registers.pc++;
		cpu_registers.pc &= 0xFFFF;

		core_advance_cpu_clocks(4);
	}
}

void cpu_generic_ret_conditional(
	const uint8_t condition) { // Generic conditional return from stack
	printf("[+] Executing conditional RET");
	core_advance_cpu_clocks(8);

	if (condition) {
		uint32_t temp = memory_bus_read(cpu_registers.sp++);
		cpu_registers.sp &= 0xFFFF;

		core_advance_cpu_clocks(4);

		temp |= (((uint32_t)memory_bus_read(cpu_registers.sp++)) << 8);
		cpu_registers.sp &= 0xFFFF;

		core_advance_cpu_clocks(4);

		cpu_registers.pc = temp;

		core_advance_cpu_clocks(4);
	}
}

void cpu_generic_jp_conditional(
	const uint8_t condition) { // Conditional jump to value in the
				   // instruction operand
	printf("[+] Executing conditional JP");
	core_advance_cpu_clocks(4);

	if (condition) {
		uint32_t temp = memory_bus_read(cpu_registers.pc++);

		core_advance_cpu_clocks(4);

		temp |= (((uint32_t)memory_bus_read(cpu_registers.pc++)) << 8);

		core_advance_cpu_clocks(4);

		cpu_registers.pc = temp;
	} else {
		cpu_registers.pc++;

		core_advance_cpu_clocks(4);

		cpu_registers.pc++;

		core_advance_cpu_clocks(4);
	}
}

void cpu_generic_jr_conditional(const uint8_t condition) {
	printf("[+] Executing conditional JR");
	core_advance_cpu_clocks(4);

	if (condition) {
		uint32_t temp = memory_bus_read(cpu_registers.pc++);

		core_advance_cpu_clocks(4);

		cpu_registers.pc = ((cpu_registers.pc + (int8_t)temp) & 0xFFFF);

		core_advance_cpu_clocks(4);
	} else {
		cpu_registers.pc++;

		core_advance_cpu_clocks(4);
	}
}
