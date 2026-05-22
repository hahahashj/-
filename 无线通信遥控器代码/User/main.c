#include "./SYSTEM/sys/sys.h"
#include "./BSP/NRF24L01/nrf24l01.h"
#include "./BSP/JOYSTICK/joystick.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/OLED/oledui.h"
#include "./BSP/OLED/oled.h"
#include "./BSP/II2C/i2c.h"
#include "FreeRTOS.h"
#include "task.h"
#include "string.h"
#include "queue.h"

// 初始任务
#define TASK_NAME "start_task"
#define TASK_STACK 128
#define TASK_PRIORITY 4
TaskHandle_t task_handle;
void start_task(void *pvParameters);

// OLED任务
#define OLED_TASK_NAME "oled_task"
#define OLED_TASK_STACK 256
#define OLED_TASK_PRIORITY 1
TaskHandle_t oled_handle;

// JOYSTICK任务
#define JOYSTICK_TASK_NAME "joystick_task"
#define JOYSTICK_TASK_STACK 256
#define JOYSTICK_TASK_PRIORITY 2
TaskHandle_t joystick_handle;

// NRF24L01任务
#define NRF_TASK_NAME "nrf_task"
#define NRF_TASK_STACK 256
#define NRF_TASK_PRIORITY 3
TaskHandle_t nrf_handle;

int main(void)
{
	HAL_Init();
	sys_stm32_clock_init(RCC_PLL_MUL9);
	delay_init(72);
	MX_I2C1_Init();
	OLED_Init();
	nrf24l01_init();
	usart_init(115200);

	xTaskCreate((TaskFunction_t)start_task,
				(char *)TASK_NAME,
				(configSTACK_DEPTH_TYPE)TASK_STACK,
				(void *)NULL,
				(UBaseType_t)TASK_PRIORITY,
				(TaskHandle_t *)&task_handle);

	vTaskStartScheduler();

	while (1)
		;
}

void start_task(void *pvParameters)
{
	taskENTER_CRITICAL();

	xTaskCreate((TaskFunction_t)joystick_task,
				(char *)JOYSTICK_TASK_NAME,
				(configSTACK_DEPTH_TYPE)JOYSTICK_TASK_STACK,
				(void *)NULL,
				(UBaseType_t)JOYSTICK_TASK_PRIORITY,
				(TaskHandle_t *)&joystick_handle);

	xTaskCreate((TaskFunction_t)nrf_task,
				(char *)NRF_TASK_NAME,
				(configSTACK_DEPTH_TYPE)NRF_TASK_STACK,
				(void *)NULL,
				(UBaseType_t)NRF_TASK_PRIORITY,
				(TaskHandle_t *)&nrf_handle);

	xTaskCreate((TaskFunction_t)oled_task,
				(char *)OLED_TASK_NAME,
				(configSTACK_DEPTH_TYPE)OLED_TASK_STACK,
				(void *)NULL,
				(UBaseType_t)OLED_TASK_PRIORITY,
				(TaskHandle_t *)&oled_handle);

	taskEXIT_CRITICAL();

	vTaskDelete(NULL);
}
