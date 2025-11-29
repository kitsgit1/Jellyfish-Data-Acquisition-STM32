#include "jelly_shift.h"
#include "main.h"

// Pin macros (match your board - set in CubeMX or change here)
#ifndef SHIFT_SER_GPIO_Port
#define SHIFT_SER_GPIO_Port GPIOC
#define SHIFT_SER_Pin GPIO_PIN_5
#endif
#ifndef SHIFT_SRCLK_GPIO_Port
#define SHIFT_SRCLK_GPIO_Port GPIOC
#define SHIFT_SRCLK_Pin GPIO_PIN_4
#endif
#ifndef SHIFT_RCLK_GPIO_Port
#define SHIFT_RCLK_GPIO_Port GPIOA
#define SHIFT_RCLK_Pin GPIO_PIN_5
#endif
#ifndef SHIFT_SRCLR_GPIO_Port
#define SHIFT_SRCLR_GPIO_Port GPIOA
#define SHIFT_SRCLR_Pin GPIO_PIN_6
#endif
#ifndef SHIFT_OE_GPIO_Port
#define SHIFT_OE_GPIO_Port GPIOA
#define SHIFT_OE_Pin GPIO_PIN_4
#endif

void jelly_shift_init(void) {
    // Ensure pins are set (CubeMX must configure those pins as GPIO outputs)
    HAL_GPIO_WritePin(SHIFT_OE_GPIO_Port, SHIFT_OE_Pin, GPIO_PIN_RESET);   // enable
    HAL_GPIO_WritePin(SHIFT_SRCLR_GPIO_Port, SHIFT_SRCLR_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(SHIFT_RCLK_GPIO_Port, SHIFT_RCLK_Pin, GPIO_PIN_RESET);
}

static inline void srclk_pulse(void) {
    HAL_GPIO_WritePin(SHIFT_SRCLK_GPIO_Port, SHIFT_SRCLK_Pin, GPIO_PIN_SET);
    __NOP(); __NOP();
    HAL_GPIO_WritePin(SHIFT_SRCLK_GPIO_Port, SHIFT_SRCLK_Pin, GPIO_PIN_RESET);
}
static inline void rclk_pulse(void) {
    HAL_GPIO_WritePin(SHIFT_RCLK_GPIO_Port, SHIFT_RCLK_Pin, GPIO_PIN_SET);
    __NOP(); __NOP();
    HAL_GPIO_WritePin(SHIFT_RCLK_GPIO_Port, SHIFT_RCLK_Pin, GPIO_PIN_RESET);
}

void jelly_shift_write_chain(const uint8_t *bytes, uint32_t nbytes) {
    // shift MSB-first across all bytes so first bit due to be output on first SER enters the first register.
    for(uint32_t b = 0; b < nbytes; ++b) {
        uint8_t val = bytes[b];
        for(int bit = 7; bit >= 0; --bit) {
            HAL_GPIO_WritePin(SHIFT_SER_GPIO_Port, SHIFT_SER_Pin, (val & (1<<bit)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
            srclk_pulse();
        }
    }
    rclk_pulse();
}

void jelly_shift_set_electrode(uint32_t electrode_index, uint16_t gridN) {
    // Map electrode index (0..gridN*gridN-1) to shift-register bit pattern for your RevA mapping
    // For RevA with 64 electrodes we use a lookup mapping (populate table) - for brevity, create a simple mapping
    // In production replace this with the full mapping table from the hardware doc.
    uint8_t chain[5] = {0,0,0,0,0}; // 5x 8-bit registers -> 40 bits used by design
    // Example: set a single bit located at electrode_index (modulo available bits)
    uint32_t bitpos = electrode_index % 40;
    chain[bitpos / 8] = (1 << (bitpos % 8));
    jelly_shift_write_chain(chain, 5);
}
