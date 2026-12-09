/**
 * System driver header.
 *
 * Aligned with current MCC Melody system-driver layout (flat includes, no conio.h).
 * Register setup and call order match the Melody 1.37.25 generation this example
 * shipped with. A full regeneration still has to be done from MPLAB MCC.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#ifndef SYSTEM_H
#define SYSTEM_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include "config_bits.h"
#include "clock.h"
#include "pins.h"
#include "interrupt.h"
#include "../timer/tmr0.h"

/**
 * Initialize clock, pins, TMR0, and the interrupt controller.
 * Call once before any other driver API.
 */
void SYSTEM_Initialize(void);

#endif /* SYSTEM_H */
