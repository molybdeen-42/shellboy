#include <stdint.h>

void cpu_generic_dec(uint8_t *register_8bit);
void cpu_generic_ld_u8(uint8_t *register_8bit);
void cpu_generic_ld_u16(uint8_t *register_high, uint8_t *register_low);
