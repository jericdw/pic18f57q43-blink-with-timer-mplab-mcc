/**
 * System driver. Initialization order is unchanged: clock, pins, TMR0, interrupts.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#include "../system.h"

void SYSTEM_Initialize(void)
{
    CLOCK_Initialize();
    PIN_MANAGER_Initialize();
    TMR0_Initialize();
    INTERRUPT_Initialize();
}
