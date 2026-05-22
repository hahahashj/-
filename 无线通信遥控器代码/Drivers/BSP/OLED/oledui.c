#include "oledui.h"

#define ARRAY_SIZE(arr)       (sizeof(arr) / sizeof((arr)[0]))
#define OLED_FONT_SIZE        12
#define OLED_ROW_TITLE        0
#define OLED_ROW_HELP_1       6
#define OLED_ROW_HELP_2       7

#define KEY_OK_PORT           GPIOA
#define KEY_OK_PIN            GPIO_PIN_4
#define KEY_BACK_PORT         GPIOA
#define KEY_BACK_PIN          GPIO_PIN_5
#define KEY_UP_PORT           GPIOA
#define KEY_UP_PIN            GPIO_PIN_6
#define KEY_DOWN_PORT         GPIOA
#define KEY_DOWN_PIN          GPIO_PIN_7

#define KEY_NONE              0
#define KEY_OK                1
#define KEY_BACK              2
#define KEY_UP                3
#define KEY_DOWN              4

typedef enum
{
    HOME_MENU_NRF_SEND = 0,
    HOME_MENU_EXIT,
} HomeMenuItem_t;

typedef enum
{
    NRF_MENU_RECALIBRATE = 0,
    NRF_MENU_BACK,
} NrfMenuItem_t;

static MENU_UI_t s_current_ui = MENU_UI_HOME;
static uint8_t s_home_index = 0;
static uint8_t s_nrf_index = 0;
static uint8_t s_nrf_calibrated = 0;

static const char *s_home_menu[] = {
    "nrf send",
    "exit",
};

static const char *s_nrf_menu[] = {
    "recalibrate",
    "back",
};

static void oled_draw_menu_line(uint8_t row, const char *text, uint8_t selected)
{
    OLED_ShowString(0, row, (char *)text, OLED_FONT_SIZE, selected ? 1 : 0);
}

void key_gpio_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    gpio_init_struct.Pin = KEY_OK_PIN | KEY_BACK_PIN | KEY_UP_PIN | KEY_DOWN_PIN;
    gpio_init_struct.Mode = GPIO_MODE_INPUT;
    gpio_init_struct.Pull = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio_init_struct);
}

uint8_t key_scan(void)
{
    static uint8_t key_released = 1;
    const uint8_t any_key_pressed =
        (HAL_GPIO_ReadPin(KEY_OK_PORT, KEY_OK_PIN) == GPIO_PIN_RESET) ||
        (HAL_GPIO_ReadPin(KEY_BACK_PORT, KEY_BACK_PIN) == GPIO_PIN_RESET) ||
        (HAL_GPIO_ReadPin(KEY_UP_PORT, KEY_UP_PIN) == GPIO_PIN_RESET) ||
        (HAL_GPIO_ReadPin(KEY_DOWN_PORT, KEY_DOWN_PIN) == GPIO_PIN_RESET);

    if (key_released && any_key_pressed)
    {
        vTaskDelay(pdMS_TO_TICKS(20));
        key_released = 0;

        if (HAL_GPIO_ReadPin(KEY_OK_PORT, KEY_OK_PIN) == GPIO_PIN_RESET)
        {
            return KEY_OK;
        }
        if (HAL_GPIO_ReadPin(KEY_BACK_PORT, KEY_BACK_PIN) == GPIO_PIN_RESET)
        {
            return KEY_BACK;
        }
        if (HAL_GPIO_ReadPin(KEY_UP_PORT, KEY_UP_PIN) == GPIO_PIN_RESET)
        {
            return KEY_UP;
        }
        if (HAL_GPIO_ReadPin(KEY_DOWN_PORT, KEY_DOWN_PIN) == GPIO_PIN_RESET)
        {
            return KEY_DOWN;
        }
    }
    else if (!any_key_pressed)
    {
        key_released = 1;
    }

    return KEY_NONE;
}

static void menu_move_prev(uint8_t *index, uint8_t count)
{
    *index = (*index == 0) ? (count - 1) : (*index - 1);
}

static void menu_move_next(uint8_t *index, uint8_t count)
{
    *index = (*index >= (count - 1)) ? 0 : (*index + 1);
}

static void home_ui_draw(void)
{
    uint8_t i;

    OLED_Clear();
    OLED_ShowString(20, OLED_ROW_TITLE, "NRF Remote", OLED_FONT_SIZE, 0);

    for (i = 0; i < ARRAY_SIZE(s_home_menu); i++)
    {
        oled_draw_menu_line(i + 2, s_home_menu[i], (i == s_home_index));
    }

    OLED_ShowString(0, OLED_ROW_HELP_1, "OK:P4 Back:P5", OLED_FONT_SIZE, 0);
    OLED_ShowString(0, OLED_ROW_HELP_2, "Up:P6 Down:P7", OLED_FONT_SIZE, 0);
}

static void nrf_calibrate_ui(void)
{
    OLED_Clear();
    OLED_ShowString(0, 2, "Joystick", OLED_FONT_SIZE, 0);
    OLED_ShowString(0, 3, "Calibrating...", OLED_FONT_SIZE, 0);
    OLED_ShowString(0, 5, "Rotate sticks", OLED_FONT_SIZE, 0);

    joystick_calibrate_center();
    s_nrf_calibrated = 1;

    OLED_Clear();
    OLED_ShowString(0, 3, "Calibrate OK", OLED_FONT_SIZE, 0);
    vTaskDelay(pdMS_TO_TICKS(500));
}

static void nrf_ui_draw(void)
{
    char buf[32];
    uint8_t i;
    Joystick_Data_t js;
    NRF_Joystick_Packet_t pkt;

    if (s_nrf_calibrated == 0)
    {
        nrf_calibrate_ui();
    }

    js = joystick_getdata();
    pkt = joystick_make_packet(&js);

    OLED_Clear();

    snprintf(buf, sizeof(buf), "LY:%6d", pkt.y);
    OLED_ShowString(0, 0, buf, OLED_FONT_SIZE, 0);

    snprintf(buf, sizeof(buf), "RX:%6d", pkt.x);
    OLED_ShowString(0, 1, buf, OLED_FONT_SIZE, 0);

    for (i = 0; i < ARRAY_SIZE(s_nrf_menu); i++)
    {
        oled_draw_menu_line(i + 3, s_nrf_menu[i], (i == s_nrf_index));
    }

    OLED_ShowString(0, OLED_ROW_HELP_1, "OK Sel Back Exit", OLED_FONT_SIZE, 0);
    OLED_ShowString(0, OLED_ROW_HELP_2, "Up/Down Move", OLED_FONT_SIZE, 0);
}

static void home_ui_handle_key(uint8_t key)
{
    if (key == KEY_UP)
    {
        menu_move_prev(&s_home_index, ARRAY_SIZE(s_home_menu));
    }
    else if (key == KEY_DOWN)
    {
        menu_move_next(&s_home_index, ARRAY_SIZE(s_home_menu));
    }
    else if (key == KEY_OK)
    {
        switch ((HomeMenuItem_t)s_home_index)
        {
        case HOME_MENU_NRF_SEND:
            s_nrf_index = 0;
            s_nrf_calibrated = 0;
            s_current_ui = MENU_UI_NRF;
            break;

        case HOME_MENU_EXIT:
            OLED_Clear();
            OLED_ShowString(20, 3, "System Exit", OLED_FONT_SIZE, 0);
            vTaskDelay(pdMS_TO_TICKS(500));
            break;

        default:
            break;
        }
    }
}

static void nrf_ui_handle_key(uint8_t key)
{
    if (key == KEY_UP)
    {
        menu_move_prev(&s_nrf_index, ARRAY_SIZE(s_nrf_menu));
    }
    else if (key == KEY_DOWN)
    {
        menu_move_next(&s_nrf_index, ARRAY_SIZE(s_nrf_menu));
    }
    else if (key == KEY_BACK)
    {
        s_current_ui = MENU_UI_HOME;
    }
    else if (key == KEY_OK)
    {
        switch ((NrfMenuItem_t)s_nrf_index)
        {
        case NRF_MENU_RECALIBRATE:
            s_nrf_calibrated = 0;
            break;

        case NRF_MENU_BACK:
            s_current_ui = MENU_UI_HOME;
            break;

        default:
            break;
        }
    }
}

void oled_task(void *pvParameters)
{
    uint8_t key;

    (void)pvParameters;

    key_gpio_init();
    joystick_init();
    vTaskDelay(pdMS_TO_TICKS(200));

    for (;;)
    {
        key = key_scan();

        switch (s_current_ui)
        {
        case MENU_UI_HOME:
            home_ui_handle_key(key);
            home_ui_draw();
            break;

        case MENU_UI_NRF:
            nrf_ui_handle_key(key);
            if (s_current_ui == MENU_UI_NRF)
            {
                nrf_ui_draw();
            }
            else
            {
                home_ui_draw();
            }
            break;

        default:
            s_current_ui = MENU_UI_HOME;
            home_ui_draw();
            break;
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
