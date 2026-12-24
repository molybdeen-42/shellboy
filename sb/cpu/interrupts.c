#include "interrupts.h"
#include "../emulator_core.h"
#include "cpu.h"
#include "memory_bus.h"

void interrupt_enable_write(uint8_t value) { memory[IE_ADDRESS] = value; }

void interrupt_flag_write(uint8_t value) { memory[IF_ADDRESS] = value; }

void interrupt_raise_flag(uint8_t flag) { memory[IF_ADDRESS] |= flag; }

void interrupt_jump_to(uint16_t address) {
	core_advance_cpu_clocks(4);

	const uint8_t pc_high = ((cpu_registers.pc & 0xFF00) >> 8);
	const uint8_t pc_low = (cpu_registers.pc & 0x00FF);
	cpu_registers.sp--;

	core_advance_cpu_clocks(4);

	memory_bus_write(cpu_registers.sp--, pc_high);

	core_advance_cpu_clocks(4);

	memory_bus_write(cpu_registers.sp, pc_low);

	core_advance_cpu_clocks(4);

	cpu_registers.pc = address;
	interrupt_master_enable = false;

	core_advance_cpu_clocks(4);
}

void interrupt_service_routine() {
	const uint8_t interrupt_enable = memory[IE_ADDRESS];
	const uint8_t interrupt_flag = memory[IF_ADDRESS];
	const bool interrupt_pending =
		(((interrupt_enable & interrupt_flag) & 0x1F) != 0x00);

	if (interrupt_pending) {
		if (cpu_halt_count == 1) {
			core_advance_cpu_clocks(4);
			cpu_halt_count = 0;
		}

		if (!interrupt_master_enable) {
			return;
		}

		const bool enable_vblank = CHECK_BIT(interrupt_enable, 0);
		const bool enable_stat = CHECK_BIT(interrupt_enable, 1);
		const bool enable_timer = CHECK_BIT(interrupt_enable, 2);
		const bool enable_serial = CHECK_BIT(interrupt_enable, 3);
		const bool enable_joypad = CHECK_BIT(interrupt_enable, 4);

		const bool flag_vblank = CHECK_BIT(interrupt_flag, 0);
		const bool flag_stat = CHECK_BIT(interrupt_flag, 1);
		const bool flag_timer = CHECK_BIT(interrupt_flag, 2);
		const bool flag_serial = CHECK_BIT(interrupt_flag, 3);
		const bool flag_joypad = CHECK_BIT(interrupt_flag, 4);

		if (enable_vblank && flag_vblank) {
			CLEAR_BIT(memory[IF_ADDRESS], 0);
			interrupt_jump_to(INTERRUPT_HANDLER_VBLANK);
		} else if (enable_stat && flag_stat) {
			CLEAR_BIT(memory[IF_ADDRESS], 1);
			interrupt_jump_to(INTERRUPT_HANDLER_STAT);
		} else if (enable_timer && flag_timer) {
			CLEAR_BIT(memory[IF_ADDRESS], 2);
			interrupt_jump_to(INTERRUPT_HANDLER_TIMER);
		} else if (enable_serial && flag_serial) {
			CLEAR_BIT(memory[IF_ADDRESS], 3);
			interrupt_jump_to(INTERRUPT_HANDLER_SERIAL);
		} else if (enable_joypad && flag_joypad) {
			CLEAR_BIT(memory[IF_ADDRESS], 4);
			interrupt_jump_to(INTERRUPT_HANDLER_JOYPAD);
		}
	}
}
