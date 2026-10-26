#include <stdint.h>
#include <stdbool.h>

#define MAX_CARTRIDGE_SIZE 1024 * 1024

extern uint8_t cartridge_data[MAX_CARTRIDGE_SIZE];
extern bool cartridge_loaded;

struct cartridge_header {
	uint8_t entry_point[4];
	uint8_t nintendo_logo[48];
	uint8_t title[15];
	uint8_t cgb_flag;
	uint8_t new_licensee_code[2];
	uint8_t sgb_flag;
	uint8_t cartridge_type;
	uint8_t rom_size;
	uint8_t ram_size;
	uint8_t destination_code;
	uint8_t old_licensee_code;
	uint8_t mask_rom_version_number;
	uint8_t header_checksum;
	uint8_t global_checksum[2];
};

extern struct cartridge_header* cartridge_header_ptr;

bool open_cartridge_file();
void cartridge_debug_info();
uint8_t cartridge_load(const char* filename);
