#include "timer.h"
#include "memory_bus.h"
#include "interrupts.h"
#include <stdbool.h>

extern uint8_t cpu_halt_count;

const uint8_t timer_tac_edge_bits[4] = { 9, 3, 5, 7 };

struct gb_timer_registers *timer_registers = (struct gb_timer_registers *)(memory + 0xFF04);

uint16_t timer_internal_sysclock = 0;
uint8_t timer_interrupt_delay = 0;

void timer_init() {
	timer_internal_sysclock = 0xABCC;
	timer_registers->timer_div = 0xAB;
	timer_registers->timer_tima = 0;
	timer_registers->timer_tma = 0;
	timer_registers->timer_tac = 0;
}

void timer_check_clock_edges(const uint16_t previous_sysclock) {
	const uint8_t previous_div = timer_registers->timer_div;
	const bool previous_div_bit_4 = ((timer_registers->timer_div >> 4) & 1);

	timer_registers->timer_div = (timer_internal_sysclock >> 8);
	const bool current_div_bit_4 = ((timer_registers->timer_div >> 4) & 1);
	if (previous_div_bit_4 && !current_div_bit_4) {
		// TODO: Tick APU counter
	}

	const bool tac_timer_enable = CHECK_BIT(timer_registers->timer_tac, 2);

	if (!tac_timer_enable) {
		return;
	}

	const uint8_t tac_clock_select = timer_registers->timer_tac & 0xb00000011;
	const uint16_t tac_divider_bit = timer_tac_edge_bits[tac_clock_select];
	const bool previous_edge = CHECK_BIT(previous_sysclock, tac_divider_bit);
	const bool current_edge = CHECK_BIT(timer_internal_sysclock, tac_divider_bit);

	if (previous_edge && !current_edge) {
		timer_tick_tima();
	}
}

void timer_inc_div(const uint8_t cycles) {
	for (uint8_t c = 0; c < cycles; c++) {
		const uint16_t previous_sysclock = timer_internal_sysclock;
		timer_internal_sysclock++;

		timer_check_clock_edges(previous_sysclock);
	}
}

void timer_advance_clocks(const uint8_t cycles) {
	if (timer_interrupt_delay > 0) {
		for (uint8_t c = 0; c < cycles; c++) {
			timer_interrupt_delay--;

			if (timer_interrupt_delay == 0) {
				interrupt_raise_flag(INTERRUPT_FLAG_TIMER);
				break;
			}
		}
	}

	if (cpu_halt_count == 2) {
		return;
	}

	timer_inc_div(cycles);
}

void timer_div_write(const uint8_t value) {
	const uint16_t previous_sysclock = timer_internal_sysclock;

	timer_internal_sysclock = 0x0000;
	timer_check_clock_edges(previous_sysclock);
}

void timer_tick_tima() {
	if (timer_registers->timer_tima < 255) {
		timer_registers->timer_tima++;
	} else {
		timer_registers->timer_tima = timer_registers->timer_tma;
		timer_interrupt_delay = 4;
	}
}
