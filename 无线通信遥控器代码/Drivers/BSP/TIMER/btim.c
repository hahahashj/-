#include "./BSP/TIMER/btim.h"
#include "./SYSTEM/usart/usart.h"

TIM_HandleTypeDef tim2_handler; // TIM2句柄
TIM_HandleTypeDef tim3_handler; // TIM3句柄

/**
 * @brief       基本定时器TIMX中断服务函数
 * @param       无
 * @retval      无
 */
void BTIM_TIM2_INT_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&tim2_handler); /*定时器回调函数*/
}
void BTIM_TIM3_INT_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&tim3_handler); /*定时器回调函数*/
}
/**
 * @brief       回调函数，定时器中断服务函数调用
 * @param       无
 * @retval      无
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim == (&tim2_handler))
    {
        printf("timer2优先级为4，执行...\r\n");
    }
    else if (htim == (&tim3_handler))
    {
        printf("timer3优先级为6，执行...\r\n");
    }
}

/**
 * @brief       基本定时器TIMX定时中断初始化函数
 * @note
 *              基本定时器的时钟来自APB1,当PPRE1 ≥ 2分频的时候
 *              基本定时器的时钟为APB1时钟的2倍, 而APB1为36M, 所以定时器时钟 = 72Mhz
 *              定时器溢出时间计算方法: Tout = ((arr + 1) * (psc + 1)) / Ft us.
 *              Ft=定时器工作频率,单位:Mhz
 *
 * @param       arr: 自动重装值。
 * @param       psc: 时钟预分频数
 * @retval      无
 */
void btim_tim2_int_init(uint16_t arr, uint16_t psc)
{
    tim2_handler.Instance = BTIM_TIM2_INT;                    /*通用定时器X*/
    tim2_handler.Init.Prescaler = psc;                        /* 设置预分频器  */
    tim2_handler.Init.CounterMode = TIM_COUNTERMODE_UP;       /* 向上计数器 */
    tim2_handler.Init.Period = arr;                           /*自动装载值*/
    tim2_handler.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1; /*时钟分频因子*/
    HAL_TIM_Base_Init(&tim2_handler);

    HAL_TIM_Base_Start_IT(&tim2_handler); /*使能通用定时器x和及其更新中断：TIM_IT_UPDATE*/
}
void btim_tim3_int_init(uint16_t arr, uint16_t psc)
{
    tim3_handler.Instance = BTIM_TIM3_INT;                    /*通用定时器X*/
    tim3_handler.Init.Prescaler = psc;                        /* 设置预分频器  */
    tim3_handler.Init.CounterMode = TIM_COUNTERMODE_UP;       /* 向上计数器 */
    tim3_handler.Init.Period = arr;                           /*自动装载值*/
    tim3_handler.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1; /*时钟分频因子*/
    HAL_TIM_Base_Init(&tim3_handler);

    HAL_TIM_Base_Start_IT(&tim3_handler); /*使能通用定时器x和及其更新中断：TIM_IT_UPDATE*/
}

/**
 * @brief       定时器底册驱动，开启时钟，设置中断优先级
                此函数会被HAL_TIM_Base_Init()函数调用
 * @param       无
 * @retval      无
 */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == BTIM_TIM2_INT)
    {
        BTIM_TIM2_INT_CLK_ENABLE();                     /*使能TIM时钟*/
        HAL_NVIC_SetPriority(BTIM_TIM2_INT_IRQn, 4, 0); /* 抢占1，子优先级3，组2 */
        HAL_NVIC_EnableIRQ(BTIM_TIM2_INT_IRQn);         /*开启ITM2中断*/
    }
    else if (htim->Instance == BTIM_TIM3_INT)
    {

        BTIM_TIM3_INT_CLK_ENABLE();                     /*使能TIM时钟*/
        HAL_NVIC_SetPriority(BTIM_TIM3_INT_IRQn, 6, 0); /* 抢占1，子优先级3，组2 */
        HAL_NVIC_EnableIRQ(BTIM_TIM3_INT_IRQn);         /*开启ITM3中断*/
    }
}
