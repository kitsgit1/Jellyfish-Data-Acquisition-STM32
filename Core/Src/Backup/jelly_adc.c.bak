#include "jelly_adc.h"
#include "jelly_shift.h"
#include "jelly_psram.h"
#include "jelly_usb.h"
#include "main.h"
#include <string.h>

extern ADC_HandleTypeDef hadc1; // created by CubeMX

static uint32_t local_frame_buf[4096]; // reserve for up to 64x64=4096 (must be enough)
static uint32_t pixel_idx = 0;
//static uint32_t current_seq = 0;
static uint16_t active_gridN = JELLY_DEFAULT_GRIDN;

void jelly_adc_init(jelly_system_t *cfg) {
    // Configure ADC if additional configuration needed; CubeMX initial setup used
    active_gridN = cfg->gridN;
    pixel_idx = 0;
}

void jelly_adc_on_dma_done(void *hadc, jelly_system_t *cfg) {
    // Called from HAL ADC Conv complete
    // Read value from ADC data register or DMA buffer
    uint32_t val = HAL_ADC_GetValue(&hadc1); // if using single conv
    local_frame_buf[pixel_idx++] = val;
    if(pixel_idx >= (uint32_t)(active_gridN * active_gridN)) {
        // commit frame
        uint32_t payload_len = active_gridN * active_gridN * 4;
        uint8_t *payload = (uint8_t*)local_frame_buf;
        uint32_t seq = ++cfg->seq;
        jelly_psram_store_frame(seq, /*timestamp*/ HAL_GetTick(), active_gridN, payload, payload_len);
        if(cfg->stream_to_usb) jelly_usb_send_frame(seq, HAL_GetTick(), active_gridN, payload, payload_len);
        //if(cfg->stream_to_sd) jelly_sd_write_frame(seq, HAL_GetTick(), active_gridN, payload, payload_len);
        if(cfg->stream_to_uart) {
            // optional uart stream (blocking)
            // HAL_UART_Transmit(&huart1, payload, payload_len, HAL_MAX_DELAY);
        }
        pixel_idx = 0;
    }
}

void jelly_adc_continuous_acquisition(jelly_system_t *cfg)
{
    if (!cfg->acquisition_running)
        return;

    uint32_t total = cfg->gridN * cfg->gridN;

    for (uint32_t pix = 0; pix < total; pix++) {

        // Select electrode for this pixel
        jelly_shift_set_electrode(pix, cfg->gridN);

        // Allow settling time
        HAL_Delay((cfg->settle_us + 999) / 1000);

        // Sample ADC sample_count times and average
        uint32_t sum = 0;
        for (uint16_t s = 0; s < cfg->sample_count; s++) {
            if (HAL_OK == HAL_ADC_Start(&hadc1)) {
                if (HAL_OK == HAL_ADC_PollForConversion(&hadc1, 10)) {
                    sum += HAL_ADC_GetValue(&hadc1);
                }
                HAL_ADC_Stop(&hadc1);
            }
        }

        uint32_t avg = sum / cfg->sample_count;

        // Store into frame buffer
        local_frame_buf[pix] = avg;
    }

    // ----------------------------
    // Frame complete → send it out
    // ----------------------------

    uint32_t payload_len = total * sizeof(uint32_t);
    uint8_t *payload     = (uint8_t *)local_frame_buf;

    uint32_t seq = ++cfg->seq;
    uint32_t ts  = HAL_GetTick();

    // Store a copy in PSRAM ring buffer
    jelly_psram_store_frame(seq, ts, cfg->gridN, payload, payload_len);

    // USB Streaming
    if (cfg->stream_to_usb) {
        jelly_usb_send_frame(seq, ts, cfg->gridN, payload, payload_len);
    }

    // Optional SD / UART streaming if enabled
    // if (cfg->stream_to_sd)   jelly_sd_write_frame(seq, ts, cfg->gridN, payload, payload_len);
    // if (cfg->stream_to_uart) HAL_UART_Transmit(&huart1, payload, payload_len, HAL_MAX_DELAY);
}


