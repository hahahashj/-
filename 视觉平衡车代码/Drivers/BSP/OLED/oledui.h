#ifndef __OLEDUI_H__
#define __OLEDUI_H__

#include "./SYSTEM/sys/sys.h"
#include "./BSP/NRF24L01/nrf24l01.h"
#include "./BSP/PID/pid.h"
#include "FreeRTOS.h"
#include "task.h"
#include "oled.h"
#include "stdio.h"

typedef enum
{
    MENU_UI_HOME,
    MENU_UI_MPU,
    MENU_UI_NRF
} MENU_UI_t;

void oled_task(void *pvParameters);

#endif
