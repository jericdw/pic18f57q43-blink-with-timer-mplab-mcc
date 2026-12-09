/**
 * Old TMR0 names kept as macros so existing call sites still compile.
 *
 * Melody's current generator marks Timer0_OverflowCallbackRegister and
 * TMR0_OverflowCallbackRegister as deprecated aliases of
 * TMR0_PeriodMatchCallbackRegister. On this 8-bit TMR0 the hardware event
 * is a period match (TMR0L matches TMR0H), which the Melody 1.37 driver
 * called an overflow.
 */

#ifndef TMR0_DEPRECATED_H
#define TMR0_DEPRECATED_H

#define Timer0_Initialize TMR0_Initialize
#define Timer0_Deinitialize TMR0_Deinitialize
#define Timer0_Start TMR0_Start
#define Timer0_Stop TMR0_Stop
#define Timer0_Read TMR0_CounterGet
#define TMR0_Read TMR0_CounterGet
#define Timer0_Write TMR0_CounterSet
#define TMR0_Write TMR0_CounterSet
#define Timer0_Reload TMR0_PeriodSet
#define TMR0_PeriodCountSet TMR0_PeriodSet
#define Timer0_PeriodCountSet TMR0_PeriodSet
#define Timer0_OverflowCallbackRegister TMR0_PeriodMatchCallbackRegister
#define TMR0_OverflowCallbackRegister TMR0_PeriodMatchCallbackRegister
#define Timer0_OverflowISR TMR0_ISR

#endif /* TMR0_DEPRECATED_H */
