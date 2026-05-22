#ifndef __JOYSTICK_H
#define __JOYSTICK_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "SYSTEM/sys/sys.h"
#include "BSP/ADC/adc.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define JOYSTICK_DEADZONE 150
#define JOYSTICK_ADC_CHANNELS 4
#define JOYSTICK_QUEUE_LENGTH 1
#define JOYSTICK_PACKET_HEAD 0xAA
#define JOYSTICK_PACKET_TAIL 0x55

/* ADC DMA buffer index mapping:
 * left  joystick X -> PA0 / ADC_CHANNEL_0
 * left  joystick Y -> PA1 / ADC_CHANNEL_1
 * right joystick X -> PA2 / ADC_CHANNEL_2
 * right joystick Y -> PA3 / ADC_CHANNEL_3
 */
typedef enum
{
    JOY_LEFT_X = 0,
    JOY_LEFT_Y,
    JOY_RIGHT_X,
    JOY_RIGHT_Y,
} Joystick_Axis_Index_t;

typedef struct
{
    uint16_t raw_left_x;
    uint16_t raw_left_y;
    uint16_t raw_right_x;
    uint16_t raw_right_y;

    int16_t left_x;
    int16_t left_y;
    int16_t right_x;
    int16_t right_y;

    bool left_is_moving;
    bool right_is_moving;
    bool is_moving;
} Joystick_Data_t;

#pragma pack(1)
typedef struct
{
    uint8_t head;
    int16_t x;
    int16_t y;
    uint8_t tail;
} NRF_Joystick_Packet_t;
#pragma pack()

extern QueueHandle_t JoystickQueue;

void joystick_init(void);
void joystick_calibrate_center(void);
Joystick_Data_t joystick_getdata(void);
NRF_Joystick_Packet_t joystick_make_packet(const Joystick_Data_t *js);
void joystick_task(void *pvParameters);

/* 兼容旧函数名，避免已有代码大面积改动 */
#define Joystick_CalibrateCenter joystick_calibrate_center

#endif
