#include <stdint.h>

void cpu_generic_dec_8bit(uint8_t *register_8bit);
void cpu_generic_dec_16bit(uint16_t *register_16bit);
void cpu_generic_inc_8bit(uint8_t *register_8bit);
void cpu_generic_inc_16bit(uint16_t *register_16bit);
void cpu_generic_ld_u8_u8(uint8_t *register_8bit_1, uint8_t *register_8bit_2);
void cpu_generic_ld_u8(uint8_t *register_8bit);
void cpu_generic_ld_ptr8(uint16_t *register_16bit, uint8_t *register_8bit);
void cpu_generic_ld_ptr16(uint8_t *register_8bit, uint16_t *register_16bit);
void cpu_generic_ld_u16(uint8_t *register_high, uint8_t *register_low);
void cpu_generic_add_hl_u16(uint16_t *register_16bit);
void cpu_generic_add_a_u8(uint8_t *register_8bit);
void cpu_generic_adc_a_u8(uint8_t *register_8bit);
void cpu_generic_sub_a_u8(uint8_t *register_8bit);
void cpu_generic_sbc_a_u8(uint8_t *register_8bit);
void cpu_generic_and_a_u8(uint8_t *register_8bit);
void cpu_generic_xor_a_u8(uint8_t *register_8bit);
void cpu_generic_cp_a_u8(uint8_t *register_8bit);
void cpu_generic_rst_u16(const uint16_t address);
void cpu_generic_push_u16(uint8_t *register_high, uint8_t *register_low);
void cpu_generic_pop_u16(uint8_t *register_high, uint8_t *register_low);
void cpu_generic_call_conditional(const uint8_t condition);
void cpu_generic_ret_conditional(const uint8_t condition);
void cpu_generic_jp_conditional(const uint8_t condition);
void cpu_generic_jr_conditional(const uint8_t condition);
