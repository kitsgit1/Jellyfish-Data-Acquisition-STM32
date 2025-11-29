#ifndef JELLY_PSRAM_H
#define JELLY_PSRAM_H
#include <stdint.h>

void jelly_psram_init(void);
uint32_t jelly_psram_free_bytes(void);
int jelly_psram_store_frame(uint32_t seq, uint32_t timestamp_ms, uint16_t gridN, uint8_t *payload, uint32_t payload_len);
int jelly_psram_resend_frame(uint32_t seq);

void jelly_psram_poll(void);

#endif
