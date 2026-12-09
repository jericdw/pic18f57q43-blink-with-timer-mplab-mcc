/**
 * TMR0 driver API, 8-bit mode.
 *
 * Names follow MCC Melody TMR0 driver 3.0.0 (package 5.0.0):
 * https://onlinedocs.microchip.com/oxy/GUID-420E6AAC-9141-47BF-A4C7-A6EA17246D0D-en-US-24/GUID-4B60736A-546A-48AA-AD8E-7072C5D4343F.html
 *
 * Period is the original 0.5 s setting (FOSC/4, prescale 1:1024, TMR0H = 121).
 * Older Timer0_* names are macros in tmr0_deprecated.h.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#ifndef TMR0_H
#define TMR0_H

#include <stdint.h>
#include <stdbool.h>

#define TMR0_MAX_COUNT (255U)

/* Prescaled timer clock: (FOSC/4)/1024 = 250000/1024 Hz, truncated. */
#define TMR0_CLOCK_FREQ (244UL)

void TMR0_Initialize(void);
void TMR0_Deinitialize(void);
void TMR0_Start(void);
void TMR0_Stop(void);
uint8_t TMR0_CounterGet(void);
void TMR0_CounterSet(uint8_t counterValue);
void TMR0_PeriodSet(uint8_t periodCount);
uint8_t TMR0_PeriodGet(void);
uint8_t TMR0_MaxCountGet(void);
void TMR0_TMRInterruptEnable(void);
void TMR0_TMRInterruptDisable(void);
void TMR0_ISR(void);
void TMR0_PeriodMatchCallbackRegister(void (*callbackHandler)(void));

#include "tmr0_deprecated.h"

#endif /* TMR0_H */
