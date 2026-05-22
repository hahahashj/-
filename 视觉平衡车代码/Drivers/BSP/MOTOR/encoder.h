#ifndef __ENCODER_H
#define __ENCODER_H

#include "./SYSTEM/sys/sys.h"

void encoder_Init(void);
int16_t encoder_get(uint8_t n);
void tim_encoder_l_Init(void);
void tim_encoder_r_Init(void);

#endif
