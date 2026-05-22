#ifndef __BTIM_H
#define __BTIM_H

#include "./SYSTEM/sys/sys.h"


#define BTIM_TIM2_INT TIM2
#define BTIM_TIM2_INT_IRQn TIM2_IRQn
#define BTIM_TIM2_INT_IRQHandler TIM2_IRQHandler
#define BTIM_TIM2_INT_CLK_ENABLE()   \
    do                               \
    {                                \
        __HAL_RCC_TIM2_CLK_ENABLE(); \
    } while (0) /* TIM2 时钟使能 */

#define BTIM_TIM3_INT TIM3
#define BTIM_TIM3_INT_IRQn TIM3_IRQn
#define BTIM_TIM3_INT_IRQHandler TIM3_IRQHandler
#define BTIM_TIM3_INT_CLK_ENABLE()   \
    do                               \
    {                                \
        __HAL_RCC_TIM3_CLK_ENABLE(); \
    } while (0) /* TIM3 时钟使能 */
/******************************************************************************************/

void btim_tim2_int_init(uint16_t arr, uint16_t psc); /* 基本定时器 定时中断初始化函数 */
void btim_tim3_int_init(uint16_t arr, uint16_t psc); /* 基本定时器 定时中断初始化函数 */

#endif
