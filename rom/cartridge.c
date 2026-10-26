#include "cartridge.h"
#include <stdio.h>
#include <stdlib.h>

uint8_t cartridge_data[MAX_CARTRIDGE_SIZE];
bool cartridge_loaded = false;
struct cartridge_header *cartridge_header_ptr =
    (struct cartridge_header *)(cartridge_data + 0x100);

bool open_cartridge_file() { return 0; }

void cartridge_debug_info() {
	printf("Entry point: %.2X%.2X%.2X%.2X\n",
	       cartridge_header_ptr->entry_point[0],
	       cartridge_header_ptr->entry_point[1],
	       cartridge_header_ptr->entry_point[2],
	       cartridge_header_ptr->entry_point[3]);

	printf("Title: %s\n", cartridge_header_ptr->title);
	printf("CGB flag: %.2X\n", cartridge_header_ptr->cgb_flag);
	printf("New license code: %.2X%.2X\n",
	       cartridge_header_ptr->new_licensee_code[0],
	       cartridge_header_ptr->new_licensee_code[1]);

	printf("SGB flag: %.2X\n", cartridge_header_ptr->sgb_flag);
	printf("Cartridge type: %.2X\n", cartridge_header_ptr->cartridge_type);
	printf("ROM size: %.2X\n", cartridge_header_ptr->rom_size);
	printf("RAM size: %.2X\n", cartridge_header_ptr->ram_size);
	printf("Destination code: %.2X\n",
	       cartridge_header_ptr->destination_code);
	printf("Old license code: %.2X\n",
	       cartridge_header_ptr->old_licensee_code);
	printf("Mask ROM version number: %.2X\n",
	       cartridge_header_ptr->mask_rom_version_number);
	printf("Header checksum: %.2X\n", cartridge_header_ptr->header_checksum);
	printf("Global checksum: %.2X%.2X\n",
	       cartridge_header_ptr->global_checksum[0],
	       cartridge_header_ptr->global_checksum[1]);
}

uint8_t cartridge_load(const char *filename) {
	FILE *file_ptr = fopen(filename, "rb");

	if (file_ptr == NULL) {
		printf("[!] Error opening cartridge file");
		exit(1);
	}

	uint8_t cartridge_size =
	    fread(cartridge_data, 1, MAX_CARTRIDGE_SIZE, file_ptr);

	fclose(file_ptr);

	return 0;
}
