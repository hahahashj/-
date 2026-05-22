#ifndef __RECV_H
#define __RECV_H

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "pid.h"
#include "string.h"

#define WIDTH_DEADBAND 10.0f

extern volatile float vision_speed_target;
extern volatile float vision_turn_target;
extern volatile uint8_t vision_valid;
extern volatile uint32_t vision_last_tick;

void recv_task(void *pvParameters);

#endif
