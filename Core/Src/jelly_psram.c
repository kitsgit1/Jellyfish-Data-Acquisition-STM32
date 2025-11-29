#include "jelly_psram.h"
#include <stdlib.h>
#include <string.h>
#include "main.h"
#include "jelly_usb.h"

// Simple ring buffer implementation in RAM or mapped PSRAM
#define PSRAM_DEFAULT_BYTES (1024*1024*4) // 4MB default
static uint8_t *psram_buf = NULL;
static uint32_t psram_size = 0;
// small index (for simplicity)
typedef struct { uint32_t seq; uint32_t ts; uint16_t gridN; uint32_t payload_off; uint32_t payload_len; } idx_t;
static idx_t *idx_table = NULL;
static uint32_t idx_cap = 0, idx_head = 0, idx_tail = 0;
static uint32_t next_off = 0;

void jelly_psram_init(void) {
    if(psram_buf) return;
    psram_size = PSRAM_DEFAULT_BYTES;
    psram_buf = malloc(psram_size);
    if(!psram_buf) { psram_size = 0; return; }
    idx_cap = 1024;
    idx_table = malloc(sizeof(idx_t) * idx_cap);
    memset(idx_table, 0, sizeof(idx_t)*idx_cap);
}

uint32_t jelly_psram_free_bytes(void) {
    if(!psram_buf) return 0;
    return psram_size - next_off;
}

int jelly_psram_store_frame(uint32_t seq, uint32_t timestamp_ms, uint16_t gridN, uint8_t *payload, uint32_t payload_len) {
    if(!psram_buf) return -1;
    if(payload_len > psram_size) return -1;
    if(next_off + payload_len > psram_size) next_off = 0;
    memcpy(psram_buf + next_off, payload, payload_len);
    idx_table[idx_head % idx_cap].seq = seq;
    idx_table[idx_head % idx_cap].ts = timestamp_ms;
    idx_table[idx_head % idx_cap].gridN = gridN;
    idx_table[idx_head % idx_cap].payload_off = next_off;
    idx_table[idx_head % idx_cap].payload_len = payload_len;
    idx_head++;
    // if wrapped and colliding with tail, advance tail
    if((idx_head - idx_tail) > idx_cap) idx_tail = idx_head - idx_cap;
    next_off += payload_len;
    if(next_off >= psram_size) next_off = 0;
    return 0;
}

int jelly_psram_resend_frame(uint32_t seq) {
    // find seq
    for(uint32_t i=idx_tail;i<idx_head;i++){
        idx_t *e = &idx_table[i % idx_cap];
        if(e->seq == seq) {
            uint8_t *payload = psram_buf + e->payload_off;
            jelly_usb_send_frame(e->seq, e->ts, e->gridN, payload, e->payload_len);
            return 0;
        }
    }
    return -1;
}

void jelly_psram_poll(void) {
    // placeholder for maintenance tasks
}
