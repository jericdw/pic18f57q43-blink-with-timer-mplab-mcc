/**
 * TMR0 8-bit driver.
 *
 * Clock source, prescale, and period match the original Melody configuration:
 * T0CS = FOSC/4, T0CKPS = 1:1024, TMR0H = 0x79 (122 counts, about 0.5 s).
 * The timer is left disabled here. main() calls TMR0_Start() after the
 * period-match callback is registered. The Melody 1.37 driver set T0EN
 * inside Initialize instead.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#include <stddef.h>
#include <xc.h>
#include "../tmr0.h"

static void (*TMR0_PeriodMatchCallback)(void);
static void TMR0_DefaultCallback(void);

void TMR0_Initialize(void)
{
    // 122 counts. At (1 MHz / 4) / 1024 this is ~0.4997 s.
    TMR0H = 0x79;
    TMR0L = 0x0;

    // T0CS FOSC/4; T0CKPS 1:1024; T0ASYNC synchronized
    T0CON1 = 0x4A;

    TMR0_PeriodMatchCallback = TMR0_DefaultCallback;

    PIR3bits.TMR0IF = 0;
    PIE3bits.TMR0IE = 1;

    // T0OUTPS 1:1; T0EN disabled; 8-bit mode
    T0CON0 = 0x00;
}

void TMR0_Deinitialize(void)
{
    T0CON0bits.T0EN = 0;
    PIR3bits.TMR0IF = 0;
    PIE3bits.TMR0IE = 0;
    T0CON0 = 0x0;
    T0CON1 = 0x0;
    TMR0H = 0xFF;
    TMR0L = 0x0;
}

void TMR0_Start(void)
{
    T0CON0bits.T0EN = 1;
}

void TMR0_Stop(void)
{
    T0CON0bits.T0EN = 0;
}

uint8_t TMR0_CounterGet(void)
{
    return TMR0L;
}

void TMR0_CounterSet(uint8_t counterValue)
{
    TMR0L = counterValue;
}

void TMR0_PeriodSet(uint8_t periodCount)
{
    TMR0H = periodCount;
}

uint8_t TMR0_PeriodGet(void)
{
    return TMR0H;
}

uint8_t TMR0_MaxCountGet(void)
{
    return TMR0_MAX_COUNT;
}

void TMR0_TMRInterruptEnable(void)
{
    PIE3bits.TMR0IE = 1;
}

void TMR0_TMRInterruptDisable(void)
{
    PIE3bits.TMR0IE = 0;
}

void TMR0_ISR(void)
{
    if (TMR0_PeriodMatchCallback != NULL)
    {
        TMR0_PeriodMatchCallback();
    }

    PIR3bits.TMR0IF = 0;
}

void TMR0_PeriodMatchCallbackRegister(void (*callbackHandler)(void))
{
    TMR0_PeriodMatchCallback = callbackHandler;
}

static void TMR0_DefaultCallback(void)
{
}
