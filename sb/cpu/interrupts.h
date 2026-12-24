#include <stdint.h>
#include <stdbool.h>

#define INTERRUPT_FLAG_VBLANK 1
#define INTERRUPT_FLAG_STAT (1 << 1)
#define INTERRUPT_FLAG_TIMER (1 << 2)
#define INTERRUPT_FLAG_SERIAL (1 << 3)
#define INTERRUPT_FLAG_JOYPAD (1 << 4)

#define INTERRUPT_HANDLER_VBLANK 0x0040
#define INTERRUPT_HANDLER_STAT 0x0048
#define INTERRUPT_HANDLER_TIMER 0x0050
#define INTERRUPT_HANDLER_SERIAL 0x0058
#define INTERRUPT_HANDLER_JOYPAD 0x0060

extern bool interrupt_master_enable;
extern uint8_t interrupt_enable_delay;
extern uint8_t cpu_halt_count; // not halted: 0, halted: 1, stop: 2


void interrupt_enable_write(uint8_t value);
void interrupt_flag_write(uint8_t value);
void interrupt_raise_flag(uint8_t flag);
void interrupt_service_routine();
