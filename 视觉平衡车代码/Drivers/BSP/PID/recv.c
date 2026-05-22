#include "recv.h"

volatile float vision_speed_target = 0.0f;
volatile float vision_turn_target = 0.0f;
volatile uint8_t vision_valid = 0;
volatile uint32_t vision_last_tick = 0;

float width_ref = 300.0f;
float k_dist = 0.5f;
float speed_raw = 0.0f;

float ramp_limit(float current, float target, float step)
{
    if (target > current + step)
        return current + step;
    if (target < current - step)
        return current - step;
    return target;
}

void recv_task(void *pvParameters)
{
    char local_buf[64];

    while (1)
    {
        if (usart1_line_ready)
        {
            taskENTER_CRITICAL();
            usart1_line_ready = 0;
            strcpy(local_buf, usart1_buf);
            taskEXIT_CRITICAL();

            if (strcmp(local_buf, "-1") == 0)
            {
                vision_speed_target *= 0.9f;
                vision_turn_target *= 0.8f;
                vision_valid = 0;
            }
            else if (sscanf(local_buf, "%f,%f", &dx, &width) == 2)
            {
                vision_last_tick = xTaskGetTickCount();

                if (fabsf(dx) < 5.0f)
                    dx = 0.0f;
                float turn_raw = 10.0f * dx / 320.0f;

                float width_err = width_ref - width;
                if (fabsf(width_err) < WIDTH_DEADBAND)
                    speed_raw = 0;
                else
                    speed_raw = k_dist * width_err;

                if (fabsf(speed_raw) > 5.0f)
                    speed_raw = (speed_raw > 0) ? 5.0f : -5.0f;

                vision_turn_target = 0.8f * vision_turn_target + 0.2f * turn_raw;
                vision_speed_target = 0.8f * vision_speed_target + 0.2f * speed_raw;

                vision_turn_target = ramp_limit(vision_turn_target, 0.0f, 0.5f);
                vision_speed_target = ramp_limit(vision_speed_target, 0.0f, 0.5f);

                vision_valid = 1;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
