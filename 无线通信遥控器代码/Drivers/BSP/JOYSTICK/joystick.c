#include "joystick.h"

QueueHandle_t JoystickQueue = NULL;

static uint16_t g_adc_dma_buf[JOYSTICK_ADC_CHANNELS];
static int16_t s_center_offset[JOYSTICK_ADC_CHANNELS] = {0};
static int16_t s_axis_pos_max[JOYSTICK_ADC_CHANNELS] = {1000, 1000, 1000, 1000};
static int16_t s_axis_neg_min[JOYSTICK_ADC_CHANNELS] = {-1000, -1000, -1000, -1000};
static uint8_t s_adc_started = 0;

static void joystick_queue_init(void)
{
    if (JoystickQueue == NULL)
    {
        JoystickQueue = xQueueCreate(JOYSTICK_QUEUE_LENGTH, sizeof(NRF_Joystick_Packet_t));
    }
}

void joystick_init(void)
{
    if (s_adc_started == 0)
    {
        adc_nch_dma_init();
        adc_dma_enable(JOYSTICK_ADC_CHANNELS, g_adc_dma_buf);
        s_adc_started = 1;
    }

    joystick_queue_init();
}

static int16_t joystick_normalize_axis(int16_t value, int16_t pos_max, int16_t neg_min)
{
    if (pos_max <= 0 || neg_min >= 0)
    {
        return 0;
    }

    if (value > 0)
    {
        if (value > pos_max)
        {
            value = pos_max;
        }
        return (int16_t)((int32_t)value * 1000 / pos_max);
    }

    if (value < neg_min)
    {
        value = neg_min;
    }
    return (int16_t)((int32_t)value * 1000 / -neg_min);
}

static int16_t joystick_get_normalized_axis(Joystick_Axis_Index_t index)
{
    int16_t value = (int16_t)g_adc_dma_buf[index] - s_center_offset[index];

    value = joystick_normalize_axis(value, s_axis_pos_max[index], s_axis_neg_min[index]);
    if (abs(value) < JOYSTICK_DEADZONE)
    {
        value = 0;
    }

    return value;
}

Joystick_Data_t joystick_getdata(void)
{
    Joystick_Data_t js = {0};

    js.raw_left_x = g_adc_dma_buf[JOY_LEFT_X];
    js.raw_left_y = g_adc_dma_buf[JOY_LEFT_Y];
    js.raw_right_x = g_adc_dma_buf[JOY_RIGHT_X];
    js.raw_right_y = g_adc_dma_buf[JOY_RIGHT_Y];

    js.left_x = joystick_get_normalized_axis(JOY_LEFT_X);
    js.left_y = joystick_get_normalized_axis(JOY_LEFT_Y);
    js.right_x = joystick_get_normalized_axis(JOY_RIGHT_X);
    js.right_y = joystick_get_normalized_axis(JOY_RIGHT_Y);

    js.left_is_moving = (js.left_x != 0 || js.left_y != 0);
    js.right_is_moving = (js.right_x != 0 || js.right_y != 0);
    js.is_moving = (js.left_is_moving || js.right_is_moving);

    return js;
}

NRF_Joystick_Packet_t joystick_make_packet(const Joystick_Data_t *js)
{
    NRF_Joystick_Packet_t pkt;

    pkt.head = JOYSTICK_PACKET_HEAD;
    pkt.y = (js != NULL) ? js->left_y : 0;
    pkt.x = (js != NULL) ? js->right_x : 0;
    pkt.tail = JOYSTICK_PACKET_TAIL;

    return pkt;
}

void joystick_calibrate_center(void)
{
    uint32_t sum[JOYSTICK_ADC_CHANNELS] = {0};
    const uint8_t center_samples = 100;
    uint8_t i;
    uint8_t ch;
    TickType_t start_tick;

    joystick_init();

    for (i = 0; i < center_samples; i++)
    {
        for (ch = 0; ch < JOYSTICK_ADC_CHANNELS; ch++)
        {
            sum[ch] += g_adc_dma_buf[ch];
        }
        vTaskDelay(pdMS_TO_TICKS(2));
    }

    for (ch = 0; ch < JOYSTICK_ADC_CHANNELS; ch++)
    {
        s_center_offset[ch] = (int16_t)(sum[ch] / center_samples);
        s_axis_pos_max[ch] = 0;
        s_axis_neg_min[ch] = 0;
    }

    /* 给用户留时间把摇杆推到各方向边界 */
    vTaskDelay(pdMS_TO_TICKS(1000));

    start_tick = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start_tick) < pdMS_TO_TICKS(3000))
    {
        for (ch = 0; ch < JOYSTICK_ADC_CHANNELS; ch++)
        {
            int16_t value = (int16_t)g_adc_dma_buf[ch] - s_center_offset[ch];

            if (value > s_axis_pos_max[ch])
            {
                s_axis_pos_max[ch] = value;
            }
            if (value < s_axis_neg_min[ch])
            {
                s_axis_neg_min[ch] = value;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void joystick_task(void *pvParameters)
{
    (void)pvParameters;

    joystick_init();

    for (;;)
    {
        Joystick_Data_t js = joystick_getdata();
        NRF_Joystick_Packet_t pkt = joystick_make_packet(&js);

        if (JoystickQueue != NULL)
        {
            xQueueOverwrite(JoystickQueue, &pkt);
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
