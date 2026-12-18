#include <stdbool.h>
#include <stdint.h>

#define SET_FLAG_ZERO(value)                                                   \
	cpu_registers.f = (cpu_registers.f & ~((uint8_t)1 << 7) |              \
			   (((uint8_t)value) << 7))
#define GET_FLAG_ZERO ((cpu_registers.f >> 7) & (uint8_t)1)

#define SET_FLAG_SUBTRACT(value)                                               \
	cpu_registers.f = (cpu_registers.f & ~((uint8_t)1 << 6) |              \
			   (((uint8_t)value) << 6))
#define GET_FLAG_SUBTRACT ((cpu_registers.f >> 6) & (uint8_t)1)

#define SET_FLAG_HALF_CARRY(value)                                             \
	cpu_registers.f = (cpu_registers.f & ~((uint8_t)1 << 5) |              \
			   (((uint8_t)value) << 5))
#define GET_FLAG_HALF_CARRY ((cpu_registers.f >> 5) & (uint8_t)1)

#define SET_FLAG_CARRY(value)                                                  \
	cpu_registers.f = (cpu_registers.f & ~((uint8_t)1 << 4) |              \
			   (((uint8_t)value) << 4))
#define GET_FLAG_CARRY ((cpu_registers.f >> 4) & (uint8_t)1)

struct gb_cpu_registers {
	struct {
		union {
			struct {
				uint8_t f; // Flags
				uint8_t a; // Accumulator
			};
			uint16_t af;
		};
	};

	struct {
		union {
			struct {
				uint8_t c;
				uint8_t b;
			};
			uint16_t bc;
		};
	};

	struct {
		union {
			struct {

				uint8_t e;
				uint8_t d;
			};
			uint16_t de;
		};
	};

	struct {
		union {
			struct {
				uint8_t l;
				uint8_t h;
			};
			uint16_t hl;
		};
	};

	struct {
		union {
			struct {
				uint8_t p;
				uint8_t s;
			};
			uint16_t sp; // Stack pointer
		};
	};

	uint16_t pc; // Program counter
};

typedef void (*cpu_execute_opcode)();

extern struct gb_cpu_registers cpu_registers;

void cpu_reset();
void cpu_get_instruction();
bool cpu_execute_instruction();

void cpu_noop();    // 0x00
void cpu_ld_bc_u16(); // 0x01
void cpu_dec_b();   // 0x05
void cpu_ld_b_u8(); // 0x06
void cpu_dec_c();   // 0x0D
void cpu_ld_c_u8(); // 0x0E

void cpu_dec_d(); // 0x15
void cpu_ld_de_u16(); // 0x11
void cpu_ld_d_u8(); // 0x16
void cpu_dec_e(); // 0x1D
void cpu_ld_e_u8(); // 0x1E

void cpu_ld_hl_u16(); // 0x21
void cpu_dec_h(); // 0x25
void cpu_ld_h_u8();   // 0x26
void cpu_dec_l(); // 0x2D
void cpu_ld_l_u8();   // 0x2E

void cpu_ld_sp_u16(); // 0x31
void cpu_ldd_hl_a(); // 0x32
void cpu_dec_a(); // 0x3D
void cpu_ld_a_u8(); // 0x3E

void cpu_xor_a_a(); // 0xAF

void cpu_jp_u16(); // 0xC3
