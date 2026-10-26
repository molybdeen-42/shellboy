#include <stdio.h>
#include <stdlib.h>

int main(void) {
	FILE *file_ptr = fopen("/home/molybdeen/projects/everboy/test/test.txt", "r");
	char contents[100];

	if (file_ptr == NULL) {
		printf("[!] Can not open file");
		exit(1);
	}

	size_t n = fread(contents, 1, 99, file_ptr);
	contents[n] = '\0';

	for (char *p = contents; *p!= '\0'; p++) {
		printf("%c", *p);
	}

	fclose(file_ptr);

	return 0;
}
