#pragma once
#include <cstdint>

void print_dynamic_array(int32_t * arr, uint32_t logic_size, uint32_t actual_size);
void append_to_dynamic_array(int32_t ** arr, uint32_t & logic_size, uint32_t & actual_size, int32_t value);
void remove_dynamic_array_head(int32_t ** arr, uint32_t & logic_size, uint32_t & actual_size);
int * create_and_random_init_dynamic_array(uint32_t & size, int32_t minimum = -128, int32_t maximum = 127);
bool dynamic_array_is_consenst(int32_t * arr, uint32_t logic_size, uint32_t actual_size);
