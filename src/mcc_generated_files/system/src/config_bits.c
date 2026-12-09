/**
 * Configuration bits, unchanged from the original Melody 1.37.25 generation.
 *
 * RSTOSC selects EXTOSC and FCMEN is on, so a missing external clock falls
 * back under the fail-safe clock monitor. CLOCK_Initialize() then switches
 * NOSC to HFINTOSC. MVECEN is OFF, so the interrupt manager uses the single
 * __interrupt() vector rather than the vector table.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

// CONFIG1
#pragma config FEXTOSC = ECH
#pragma config RSTOSC = EXTOSC

// CONFIG2
#pragma config CLKOUTEN = OFF
#pragma config FCMEN = ON
#pragma config CSWEN = ON
#pragma config PR1WAY = ON

// CONFIG3
#pragma config MVECEN = OFF
#pragma config MCLRE = EXTMCLR
#pragma config BOREN = SBORDIS
#pragma config PWRTS = PWRT_OFF
#pragma config IVT1WAY = ON
#pragma config LPBOREN = OFF

// CONFIG4
#pragma config XINST = OFF
#pragma config LVP = ON
#pragma config ZCD = OFF
#pragma config STVREN = ON
#pragma config BORV = VBOR_1P9
#pragma config PPS1WAY = ON

// CONFIG5
#pragma config WDTCPS = WDTCPS_31
#pragma config WDTE = OFF

// CONFIG6
#pragma config WDTCWS = WDTCWS_7
#pragma config WDTCCS = SC

// CONFIG7
#pragma config SAFEN = OFF
#pragma config BBEN = OFF
#pragma config BBSIZE = BBSIZE_512
#pragma config DEBUG = OFF

// CONFIG8
#pragma config WRTB = OFF
#pragma config WRTC = OFF
#pragma config WRTD = OFF
#pragma config WRTAPP = OFF
#pragma config WRTSAF = OFF

// CONFIG10
#pragma config CP = OFF
