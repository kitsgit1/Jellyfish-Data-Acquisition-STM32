#ifndef JELLY_SYSTEM_H
#define JELLY_SYSTEM_H
#include <stdint.h>
#include <stdbool.h>
#include "jelly_usart.h"

#define JELLY_DEFAULT_GRIDN 8

// Maximum RX buffer size per packet from the PC
#define JELLY_USART_RX_BUF_SIZE 256

typedef struct
{
    uint8_t enabled;          // global enable/disable via config
    uint8_t rx_buf[JELLY_USART_RX_BUF_SIZE];
    uint32_t rx_len;

    volatile uint8_t rx_ready;   // set when a full packet is received

} JellyUSARTState;

typedef struct {
    uint16_t gridN;            // number of pixels (N*N or arbitrary count)
    uint32_t seq;              // last frame seq
    bool acquisition_running;
    uint16_t sample_count;     // samples per pixel (configurable via USB)
    uint32_t settle_us;        // settle microseconds (config via USB)
    bool stream_to_usb;
    bool stream_to_sd;
    bool stream_to_uart;
    JellyUSARTState usart;
} jelly_system_t;

/* Top-level API */
void Jelly_InitFromCubeMX(void);
void Jelly_ProcessLoop(void);

/* Callbacks to forward from CubeMX / HAL */
void jelly_adc_dma_callback(void *hadc);
void jelly_usb_on_receive(uint8_t *buf, uint32_t len);
jelly_system_t *jelly_get_sys(void);

#endif // JELLY_SYSTEM_H
