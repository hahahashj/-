#include "oledui.h"

MENU_UI_t current_ui = MENU_UI_HOME;
uint8_t menu_index = 0;

static const char *home_menu[] = {
    "start mpu",
    "nrf msg",
    "exit"};

#define HOME_MENU_NUM (sizeof(home_menu) / sizeof(home_menu[0]))

void home_ui(void)
{
    uint8_t i;
    OLED_Clear();
    OLED_ShowString(20, 0, "Balance Car", 12, 0);

    for (i = 0; i < HOME_MENU_NUM; i++)
    {
        if (i == menu_index)
            OLED_ShowString(0, i + 2, (char *)home_menu[i], 12, 1);
        else
            OLED_ShowString(0, i + 2, (char *)home_menu[i], 12, 0);
    }

    OLED_ShowString(0, 6, "1:OK 2:Back", 12, 0);
    OLED_ShowString(0, 7, "3:Up 4:Down", 12, 0);
}

void mpu_ui(void)
{
    char buf[32];
    OLED_Clear();

    if (mpu_data_ready == 1)
    {
        sprintf(buf, "AX:%5.2f AY:%5.2f", mpu.ax, mpu.ay);
        OLED_ShowString(0, 0, buf, 12, 0);

        sprintf(buf, "AZ:%5.2f", mpu.az);
        OLED_ShowString(0, 1, buf, 12, 0);

        sprintf(buf, "GX:%6.1f GY:%6.1f", mpu.gx, mpu.gy);
        OLED_ShowString(0, 2, buf, 12, 0);

        sprintf(buf, "GZ:%6.1f", mpu.gz);
        OLED_ShowString(0, 3, buf, 12, 0);

        sprintf(buf, "TEMP:%5.1f C", mpu.temp);
        OLED_ShowString(0, 4, buf, 12, 0);

        sprintf(buf, "Angle:%5.1f", mpu_filt.angle);
        OLED_ShowString(0, 5, buf, 12, 0);

        sprintf(buf, "LS:%5.1f RS:%5.1f", left_speed, right_speed);
        OLED_ShowString(0, 6, buf, 12, 0);

        OLED_ShowString(0, 7, "2:Exit", 12, 0);

        mpu_data_ready = 0;
    }
    else
    {
        OLED_ShowString(0, 0, "MPU Running...", 12, 0);
        OLED_ShowString(0, 1, "2:Exit", 12, 0);
    }
}

void nrf_ui(void)
{
    char buf[32];
    OLED_Clear();

    sprintf(buf, "X:%8.1f", x_data);
    OLED_ShowString(0, 0, buf, 12, 0);

    sprintf(buf, "Y:%8.1f", y_data);
    OLED_ShowString(0, 1, buf, 12, 0);

    sprintf(buf, "dx:%6.1f", dx);
    OLED_ShowString(0, 2, buf, 12, 0);

    sprintf(buf, "width:%6.1f", width);
    OLED_ShowString(0, 3, buf, 12, 0);

    if (nrf_rx_flag)
        OLED_ShowString(0, 6, "rev ok", 12, 0);
    else
        OLED_ShowString(0, 6, "no msg", 12, 0);

    OLED_ShowString(0, 7, "2:Exit", 12, 0);
}

void oled_task(void *pvParameters)
{
    uint8_t key = 0;

    OLED_Clear();

    while (1)
    {
        key = key_scan();
        switch (current_ui)
        {
        case MENU_UI_HOME:
            if (key == 3)
            {
                if (menu_index == 0)
                    menu_index = HOME_MENU_NUM - 1;
                else
                    menu_index--;
            }
            else if (key == 4)
            {
                if (menu_index == HOME_MENU_NUM - 1)
                    menu_index = 0;
                else
                    menu_index++;
            }
            else if (key == 1)
            {
                switch (menu_index)
                {
                case 0:
                    run_flag = 1;
                    current_ui = MENU_UI_MPU;
                    OLED_Clear();
                    break;
                case 1:
                    current_ui = MENU_UI_NRF;
                    OLED_Clear();
                    break;
                case 2:
                    run_flag = 0;
                    OLED_Clear();
                    OLED_ShowString(20, 3, "System Exit", 12, 0);
                    vTaskDelay(pdMS_TO_TICKS(500));
                    break;
                }
            }
            else if (key == 2)
                run_flag = 0;
            home_ui();
            break;
        case MENU_UI_MPU:
            if (key == 1)
            {
                if (run_flag == 0)
                    run_flag = 1;
                else
                    run_flag = 0;
            }
            if (key == 2)
            {
                run_flag = 0;
                current_ui = MENU_UI_HOME;
                OLED_Clear();
            }
            else
                mpu_ui();
            break;
        case MENU_UI_NRF:
            if (key == 2)
            {
                run_flag = 0;
                current_ui = MENU_UI_HOME;
                OLED_Clear();
            }
            else
                nrf_ui();
            break;
        default:
            current_ui = MENU_UI_HOME;
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
