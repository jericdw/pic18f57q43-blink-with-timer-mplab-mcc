/**
 * Clock driver header.
 *
 * HFINTOSC is 4 MHz with NDIV 4, so FOSC is 1 MHz. _XTAL_FREQ matches that FOSC.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#ifndef CLOCK_H
#define CLOCK_H

#ifndef _XTAL_FREQ
#define _XTAL_FREQ 1000000UL
#endif

void CLOCK_Initialize(void);

#endif /* CLOCK_H */
