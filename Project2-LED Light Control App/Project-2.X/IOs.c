/*
 * File:   IOs.c
 * Author: Sarvesh Vettrivelan, Steven Wu, Paolo Abad
 *
 * Created on October 6, 2026, 10:25 PM
 */

#include "IOs.h"
#include "PWM.h" // to access activeLED and dutyCycle

#define LONG_MS      1000
#define DEBOUNCE_MS    15
#define T1_TICKS_PER_MS 25 // PWM.c sets PR1=39 at 1:1 prescaler on 1MHz Fcy -> 40us per tick. 25 ticks = 1ms.

volatile uint8_t ioEvents = 0;
static volatile uint32_t msTick = 0;

static volatile uint8_t  b1_prev, b1_level;
static volatile uint8_t  b2_prev, b2_level;
static volatile uint8_t  b3_prev, b3_level;
static volatile uint32_t b1_edge, b1_press;
static volatile uint32_t b2_edge, b2_press;
static volatile uint32_t b3_edge, b3_press;

void IOinit(void) {    
    AD1PCFG = 0xFFFF; 
    
    TRISBbits.TRISB9 = 0;   // LED1 output
    LATBbits.LATB9 = 0;
    
    TRISBbits.TRISB7 = 1;   // PB1
    TRISBbits.TRISB4 = 1;   // PB2
    TRISAbits.TRISA4 = 1;   // PB3
    
    CNPU2bits.CN23PUE = 1;  // PB1 Pull-up
    CNPU1bits.CN1PUE = 1;   // PB2 Pull-up
    CNPU1bits.CN0PUE = 1;   // PB3 Pull-up
    
    CNEN1bits.CN0IE = 1;    // PB3 CN Enable
    CNEN1bits.CN1IE = 1;    // PB2 CN Enable
    CNEN2bits.CN23IE = 1;   // PB1 CN Enable

    IPC4bits.CNIP = 6;      // Priority
    IFS1bits.CNIF = 0;      
    IEC1bits.CNIE = 1;      
    
    // Seed states
    b1_prev = b1_level = !PORTBbits.RB7;
    b2_prev = b2_level = !PORTBbits.RB4;
    b3_prev = b3_level = !PORTAbits.RA4;
}

// Debounce
void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void) {
    IFS1bits.CNIF = 0;
    uint32_t now = g_msTick;

    // PB1 (RB7) - Click & Long Press
    uint8_t r1 = !PORTBbits.RB7;
    if (r1 != b1_prev && (now - b1_edge) >= DEBOUNCE_MS) {
        b1_edge = now;
        b1_prev = r1;
        if (r1) { b1_level = 1; b1_press = now; }
        else if (b1_level) {
            b1_level = 0;
            if ((now - b1_press) >= LONG_MS) ioEvents |= EVT_PB1_LONG;
            else                             ioEvents |= EVT_PB1_CLICK;
        }
    }

    // PB2 (RB4) - Click Only
    uint8_t r2 = !PORTBbits.RB4;
    if (r2 != b2_prev && (now - b2_edge) >= DEBOUNCE_MS) {
        b2_edge = now;
        b2_prev = r2;
        if (r2) { b2_level = 1; b2_press = now; }
        else if (b2_level) { b2_level = 0; ioEvents |= EVT_PB2_CLICK; }
    }

    // PB3 (RA4) - Click Only
    uint8_t r3 = !PORTAbits.RA4;
    if (r3 != b3_prev && (now - b3_edge) >= DEBOUNCE_MS) {
        b3_edge = now;
        b3_prev = r3;
        if (r3) { b3_level = 1; b3_press = now; }
        else if (b3_level) { b3_level = 0; ioEvents |= EVT_PB3_CLICK; }
    }
}