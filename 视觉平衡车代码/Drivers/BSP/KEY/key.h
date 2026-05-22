#ifndef __KEY_H__
#define __KEY_H__

#include "./SYSTEM/sys/sys.h"
#include "FreeRTOS.h"
#include "task.h"

void key_init(void);
uint8_t key_scan(void);

#endif
