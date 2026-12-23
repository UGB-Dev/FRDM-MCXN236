/*

    Delay.h

    AUTHOR: UGB_DEV

*/

#ifndef __DELAY_H__
#define  __DELAY_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "MCXN236.h"

extern uint8_t Tick_us;
extern uint32_t Tick_ms;

void Delay_Init(void);
void Delay_MS(uint32_t ms);
void Delay_US(uint32_t us);

#ifdef __cplusplus
}
#endif
#endif // __DELAY_H__
