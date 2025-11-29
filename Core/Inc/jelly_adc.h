#ifndef JELLY_ADC_H
#define JELLY_ADC_H
#include <stdint.h>
#include "jelly_system.h"

void jelly_adc_init(jelly_system_t *cfg);
void jelly_adc_continuous_acquisition(jelly_system_t *cfg);
void jelly_adc_on_dma_done(void *hadc, jelly_system_t *cfg);

#endif
