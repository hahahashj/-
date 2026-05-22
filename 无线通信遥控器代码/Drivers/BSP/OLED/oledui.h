#ifndef __OLEDUI_H__
#define __OLEDUI_H__

#include <stdint.h>
#include <stdio.h>
#include "./SYSTEM/sys/sys.h"
#include "./BSP/OLED/oled.h"
#include "./BSP/JOYSTICK/joystick.h"
#include "./SYSTEM/usart/usart.h"
#include "FreeRTOS.h"
#include "task.h"

/* UI page */
typedef enum
{
    MENU_UI_HOME = 0,
    MENU_UI_NRF
} MENU_UI_t;

void key_gpio_init(void);
uint8_t key_scan(void);
void oled_task(void *pvParameters);

#endif
