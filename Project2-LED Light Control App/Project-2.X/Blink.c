/*
 * File:   Blink.c
 * Author: Sarvesh Vettrivelan
 *
 * Created on November 18, 2026, 4:32 PM
 */
#include "Blink.h"
#include "PWM.h"
volatile uint8_t adcDuty = 0;

static volatile uint8_t blinkState  = 0;  // 0=off phase, 1=on phase
static volatile uint8_t blinkMode   = 0;  // BLINK_MODE_ON or BLINK_MODE_OFF
static volatile uint8_t blinkActive = 0;  // 1=currently blinking

void Blink_Init(void) {
    T3CON = 0;
    T3CONbits.TCS   = 0;     // 4 MHz
    T3CONbits.TCKPS = 0b11;  // 1:256
    PR3 = 7811;              // 500 ms
    TMR3 = 0;

    IPC2bits.T3IP = 3;  
    IFS0bits.T3IF = 0;       // Clear flag
    IEC0bits.T3IE = 0;
}

void Blink_Start(uint8_t mode) {
    blinkMode   = mode;
    blinkState  = 1;   // start in ON phase so LED comes on immediately
    blinkActive = 1;
    
    dutyCycle = (blinkMode == BLINK_MODE_OFF) ? 100 : adcDuty; // ON-phase duty cycle

    TMR3 = 0;           // Reset
    IFS0bits.T3IF = 0;
    IEC0bits.T3IE = 1;  // Enable interrupt
    T3CONbits.TON = 1;  // Start timer
}

void Blink_Stop(void) {
    blinkActive     = 0;
    T3CONbits.TON   = 0;  // Stop timer
    IEC0bits.T3IE   = 0;  // Disable interrupt
    IFS0bits.T3IF   = 0;  // Clear any flag
    dutyCycle = adcDuty;  // Resume normal ADC-driven brightness
}

void __attribute__((interrupt, no_auto_psv)) _T3Interrupt(void) {
    IFS0bits.T3IF = 0;    // Clear flag first
    blinkState ^= 1;      // Toggle: 0->1 or 1->0
    dutyCycle = blinkState ? ((blinkMode == BLINK_MODE_OFF) ? 100 : adcDuty) : 0;
}
