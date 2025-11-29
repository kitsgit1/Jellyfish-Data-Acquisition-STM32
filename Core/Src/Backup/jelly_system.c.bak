#include <jelly_usart.h> // optional UART wrappers if you use HAL_UART_Transmit
#include "jelly_system.h"
#include "jelly_adc.h"
#include "jelly_usb.h"
#include "jelly_shift.h"
#include "jelly_psram.h"
#include "jelly_sd.h"
#include "main.h" // for HAL_GetTick etc.

static jelly_system_t sys;

void Jelly_InitFromCubeMX(void)
{
    // Default values
    sys.gridN = JELLY_DEFAULT_GRIDN;
    sys.seq = 0;
    sys.acquisition_running = true; // auto-stream mode by default
    sys.sample_count = 16;
    sys.settle_us = 200;
    sys.stream_to_usb = true;
    sys.stream_to_sd = true;
    sys.stream_to_uart = false;

    // Initialize modules
    jelly_shift_init();            // configure GPIO pins used by shift registers
    jelly_psram_init();            // setup PSRAM ring (OCTOSPI or malloc fallback)
    jelly_usb_init();              // initialize USB module (status reports etc)
    jelly_adc_init(&sys);          // ADC init (uses hadc1/hadc2 as configured by CubeMX)
    //jelly_sd_init();               // mount SD if present (FATFS wrapper)
}

void Jelly_ProcessLoop(void)
{
    // Drive acquisition state machine
    jelly_adc_continuous_acquisition(&sys);

    // background housekeeping
    jelly_usb_poll(); // handle ACK/NACK, send metadata, process host commands
    jelly_psram_poll(); // free or manage ring if needed
    //jelly_sd_poll(); // flush writes
    // Optionally send heartbeat every second
    static uint32_t last = 0;
    uint32_t now = HAL_GetTick();
    if(now - last > 1000) {
        last = now;
        jelly_usb_send_status("HB seq=%lu free_psram=%lu", (unsigned long)sys.seq, (unsigned long)jelly_psram_free_bytes());
    }
}

/* Forwarding callbacks - thin wrappers */
void jelly_adc_dma_callback(void *hadc)
{
    jelly_adc_on_dma_done(hadc, &sys);
}

//allow other files to access sys
jelly_system_t *jelly_get_sys(void)
{
    return &sys;
}

/* USB receive */
/*void jelly_usb_on_receive(uint8_t *buf, uint32_t len)
{
    jelly_usb_handle_packet(buf, len, &sys);
}*/
