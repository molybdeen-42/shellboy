#include <stdint.h>

#define MEMORY_SIZE (64 * 1024)
#define IF_ADDRESS 0xFF0F // Interrupt flag address
#define IE_ADDRESS 0xFFFF // Interrupt enable address

#define CLEAR_BIT(number, bit) number &= (~(1UL << bit))
#define CHECK_BIT(number, bit) ((number >> bit) & 1U)


extern uint8_t memory[MEMORY_SIZE];

uint8_t memory_bus_read(const uint16_t address);
void memory_bus_write(const uint16_t address, const uint8_t value);
