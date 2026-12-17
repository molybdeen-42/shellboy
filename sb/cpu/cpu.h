#include <stdint.h>

struct gb_cpu_registers {
	struct {
		union {
			uint8_t f; // Flags
			uint8_t a; // Accumulator
		};
		uint16_t af;
	};

	struct {
		union {
			uint8_t c;
			uint8_t b;
		};
		uint16_t bc;
	};

	struct {
		union {
			uint8_t e;
			uint8_t d;
		};
		uint16_t de;
	};

	struct {
		union {
			uint8_t l;
			uint8_t h;
		};
		uint16_t hl;
	};

	struct {
		union {
			uint8_t p;
			uint8_t s;
		};
		uint16_t sp; // Stack pointer
	};

	uint16_t pc; // Program counter
};

typedef void (*cpu_execute_opcode)();

extern struct gb_cpu_registers cpu_registers;

void cpu_reset();
void cpu_get_instruction();
void cpu_execute_instruction();
