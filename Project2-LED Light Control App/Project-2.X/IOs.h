/* 
 * File: IOs.h
 * Author: Sarvesh Vettrivelan, Steven Wu, Paolo Abad
 * Revision history: 2.0
 */

#ifndef IOS_H
#define	IOS_H

#include <xc.h>
#include <stdint.h>

// Button Event Flags
#define EVT_PB1_CLICK  0x01
#define EVT_PB1_LONG   0x02
#define EVT_PB2_CLICK  0x04
#define EVT_PB3_CLICK  0x08

// Global tick (declared in IOs.c, incremented in PWM.c's Timer1 ISR)
extern volatile uint32_t g_msTick;

// IO Variables
extern volatile uint8_t ioEvents;

void IOinit(void);

#endif