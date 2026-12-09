/**
 * Single-vector interrupt manager. Dispatches TMR0 only.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#include <xc.h>
#include "../../system/interrupt.h"
#include "../../timer/tmr0.h"

void INTERRUPT_Initialize(void)
{
    // 16CXXX compatibility mode. Matches MVECEN = OFF.
    INTCON0bits.IPEN = 0;
}

void __interrupt() INTERRUPT_InterruptManager(void)
{
    if ((PIE3bits.TMR0IE == 1) && (PIR3bits.TMR0IF == 1))
    {
        TMR0_ISR();
    }
}
