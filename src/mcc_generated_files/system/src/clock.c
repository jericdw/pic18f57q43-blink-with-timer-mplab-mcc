/**
 * Clock initialization. Register values are unchanged from the original
 * Melody generation: NOSC = HFINTOSC, NDIV = 4, HFFRQ = 4 MHz.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#include <xc.h>
#include "../clock.h"

void CLOCK_Initialize(void)
{
    // NDIV 4; NOSC HFINTOSC
    OSCCON1 = 0x62;
    OSCCON2 = 0x70;
    // SOSCPWR low power; CSWHOLD may proceed
    OSCCON3 = 0x0;
    // External and secondary oscillators left off
    OSCEN = 0x0;
    // HFFRQ 4 MHz
    OSCFRQ = 0x2;
    OSCSTAT = 0x0;
    OSCTUNE = 0x0;
    // ACTEN disabled; ACTUD enabled
    ACTCON = 0x0;
}
