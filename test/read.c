#include <stdio.h>
#include <stdint.h>

int main(void) {
	uint16_t test = 0xFF;
	
	printf("%.2X\n", (test & ~((uint16_t) 1 << 7)) >> 7);

	return 0;
}
