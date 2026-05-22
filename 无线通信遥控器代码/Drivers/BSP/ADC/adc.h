#ifndef __ADC_H
#define __ADC_H

#include "./SYSTEM/sys/sys.h"

void adc_nch_dma_init(void);
void adc_dma_enable(uint16_t cndtr, uint16_t *buf);

#endif
