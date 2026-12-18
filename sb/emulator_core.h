#include <stdint.h>

extern uint32_t core_clock_counter;

int core_initialize(const char *game_path);
void core_run();
void core_shutdown();
void core_advance_cpu_clocks(uint8_t clocks);
