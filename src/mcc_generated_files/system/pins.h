/**
 * Pin manager.
 *
 * LED_PIN is RF3, the Curiosity Nano onboard LED (active low).
 * The Melody 1.37 pin manager also emitted an unused RA4/T0CKI alias and
 * routed T0CKIPPS to RA4 even though TMR0 clocks from FOSC/4. That pin
 * wiring is removed. Reset leaves T0CKIPPS at its default, which does not
 * change the FOSC/4 timer clock.
 */

/*
Copyright (c) [2012-2020] Microchip Technology Inc.

    All rights reserved.

    You are permitted to use the accompanying software and its derivatives
    with Microchip products. See LICENSE.txt.
*/

#ifndef PINS_H
#define PINS_H

#include <xc.h>

#define INPUT   1
#define OUTPUT  0

#define HIGH    1
#define LOW     0

#define ANALOG      1
#define DIGITAL     0

#define PULL_UP_ENABLED      1
#define PULL_UP_DISABLED     0

#define LED_PIN_TRIS                 TRISFbits.TRISF3
#define LED_PIN_LAT                  LATFbits.LATF3
#define LED_PIN_PORT                 PORTFbits.RF3
#define LED_PIN_WPU                  WPUFbits.WPUF3
#define LED_PIN_OD                   ODCONFbits.ODCF3
#define LED_PIN_ANS                  ANSELFbits.ANSELF3
#define LED_PIN_SetHigh()            do { LATFbits.LATF3 = 1; } while(0)
#define LED_PIN_SetLow()             do { LATFbits.LATF3 = 0; } while(0)
#define LED_PIN_Toggle()             do { LATFbits.LATF3 = ~LATFbits.LATF3; } while(0)
#define LED_PIN_GetValue()           PORTFbits.RF3
#define LED_PIN_SetDigitalInput()    do { TRISFbits.TRISF3 = 1; } while(0)
#define LED_PIN_SetDigitalOutput()   do { TRISFbits.TRISF3 = 0; } while(0)
#define LED_PIN_SetPullup()          do { WPUFbits.WPUF3 = 1; } while(0)
#define LED_PIN_ResetPullup()        do { WPUFbits.WPUF3 = 0; } while(0)
#define LED_PIN_SetPushPull()        do { ODCONFbits.ODCF3 = 0; } while(0)
#define LED_PIN_SetOpenDrain()       do { ODCONFbits.ODCF3 = 1; } while(0)
#define LED_PIN_SetAnalogMode()      do { ANSELFbits.ANSELF3 = 1; } while(0)
#define LED_PIN_SetDigitalMode()     do { ANSELFbits.ANSELF3 = 0; } while(0)

void PIN_MANAGER_Initialize(void);

#endif /* PINS_H */
