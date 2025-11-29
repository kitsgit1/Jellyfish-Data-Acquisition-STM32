#ifndef JELLY_SHIFT_H
#define JELLY_SHIFT_H
#include <stdint.h>

void jelly_shift_init(void);
void jelly_shift_write_chain(const uint8_t *bytes, uint32_t nbytes);
void jelly_shift_set_electrode(uint32_t electrode_index, uint16_t gridN); // map arbitrary index to shift bits

#endif
