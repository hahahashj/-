#include "./SYSTEM/sys/sys.h"
#include "./BSP/NRF24L01/nrf24l01.h"
#include "./BSP/MPU6050/mpu6050.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/MOTOR/encoder.h"
#include "./BSP/OLED/oledui.h"
#include "./BSP/OLED/oled.h"
#include "./BSP/PID/pid.h"
#include "FreeRTOS.h"
#include "task.h"

// 初始任务
#define TASK_NAME "start_task"
#define TASK_STACK 128
#define TASK_PRIORITY 4
TaskHandle_t task_handle;
void start_task(void *pvParameters);

// 信息接收任务
#define RECV_TASK_NAME "recv_task"
#define RECV_TASK_STACK 256
#define RECV_TASK_PRIORITY 3
TaskHandle_t recv_handle;

// NRF24L01任务
#define NRF_TASK_NAME "nrf_task"
#define NRF_TASK_STACK 128
#define NRF_TASK_PRIORITY 2
TaskHandle_t nrf_handle;

// OLED任务
#define OLED_TASK_NAME "oled_task"
#define OLED_TASK_STACK 256
#define OLED_TASK_PRIORITY 1
TaskHandle_t oled_handle;

int main(void)
{
	HAL_Init();
	sys_stm32_clock_init(RCC_PLL_MUL9);
	delay_init(72);
	i2c_init();
	key_init();
	OLED_Init();
	mpu6050_init();
	encoder_Init();
	nrf24l01_init();
	usart2_init(9600);
	usart_init(115200);
	tim_pwm_init(100 - 1, 36 - 1);
	tim_pid_Init(1000 - 1, 72 - 1);
	pid_init(&angle_pid, -6.0f, -0.40f, -29.0f, 20, 100);
	pid_init(&speed_pid, -0.95f, -0.12f, 0.0f, 30, 20);
	pid_init(&turn_pid, -0.7f, -1.0f, 0.0f, 20, 20);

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

	xTaskCreate((TaskFunction_t)recv_task,
				(char *)RECV_TASK_NAME,
				(configSTACK_DEPTH_TYPE)RECV_TASK_STACK,
				(void *)NULL,
				(UBaseType_t)RECV_TASK_PRIORITY,
				(TaskHandle_t *)&recv_handle);

	taskEXIT_CRITICAL();

	vTaskDelete(NULL);
}
