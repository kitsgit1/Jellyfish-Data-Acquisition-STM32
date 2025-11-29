#include "jelly_testElectrode.h"
#include "main.h"

// Pin macros (match your board - set in CubeMX or change here)
#ifndef TEST_ELECTRODE_Port
#define TEST_ELECTRODE_GPIO_Port GPIOE
#define TEST_ELECTRODE_S0_Pin GPIO_PIN_2
#define TEST_ELECTRODE_S1_Pin GPIO_PIN_3
#define TEST_ELECTRODE_S2_Pin GPIO_PIN_4
#endif

void jelly_test_electrode_set(uint8_t pos){
    // Ensure pins are set (CubeMX must configure those pins as GPIO outputs)
	GPIO_PinState s0_state = (pos & 0x1)?GPIO_PIN_SET:GPIO_PIN_RESET;
	GPIO_PinState s1_state = (pos & 0x2)?GPIO_PIN_SET:GPIO_PIN_RESET;
	GPIO_PinState s2_state = (pos & 0x4)?GPIO_PIN_SET:GPIO_PIN_RESET;

    HAL_GPIO_WritePin(TEST_ELECTRODE_GPIO_Port, TEST_ELECTRODE_S0_Pin, s0_state);
    HAL_GPIO_WritePin(TEST_ELECTRODE_GPIO_Port, TEST_ELECTRODE_S1_Pin, s1_state);
    HAL_GPIO_WritePin(TEST_ELECTRODE_GPIO_Port, TEST_ELECTRODE_S2_Pin, s2_state);
}
