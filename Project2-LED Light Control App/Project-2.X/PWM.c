/*
 * File:   PWM.c
 * Author: Sarvesh Vettrivelan
 *
 * Created on November 18, 2026, 4:32 PM
 */
#include "PWM.h"

#define LED1_TRIS  TRISBbits.TRISB9  
#define LED1_LAT   LATBbits.LATB9    // RB9
#define LED2_TRIS  TRISAbits.TRISA6 
#define LED2_LAT   LATAbits.LATA6    // RA6

volatile uint8_t dutyCycle = 0;  
volatile uint8_t activeLED = 1;  // 1=LED1(RB9), 2=LED2(RA6)
static volatile uint8_t pwmCounter = 0;

volatile uint32_t g_msTick = 0;
static volatile uint8_t msCounter = 0;

void PWM_Init(void) {
    // Set both LED pins as outputs and LOW to start.
    LED1_TRIS = 0;  LED1_LAT = 0;
    LED2_TRIS = 0;  LED2_LAT = 0;

    T1CON = 0;     
    T1CONbits.TCS   = 0;
    T1CONbits.TCKPS = 0b00;  // 1:1
    PR1 = 159;
    TMR1 = 0;

    IPC0bits.T1IP = 4;  
    IFS0bits.T1IF = 0;  // Clear flag
    IEC0bits.T1IE = 1;  // Enable Timer1 interrupt
    T1CONbits.TON = 1;  // Start the timer
}

void PWM_SetDuty(uint8_t percent) {
    if (percent > 100) percent = 100;
    dutyCycle = percent;
}

void PWM_SetActiveLED(uint8_t led) {
    LED1_LAT  = 0;      // LOW before switching
    LED2_LAT  = 0;
    activeLED = led;
}

void PWM_Stop(void) {
    dutyCycle = 0;
    LED1_LAT  = 0;
    LED2_LAT  = 0;
}

void __attribute__((interrupt, no_auto_psv)) _T1Interrupt(void) {
    IFS0bits.T1IF = 0;
    if (++msCounter >= 25) {
        msCounter = 0;
        g_msTick++;
    }
    if (++pwmCounter >= 100) pwmCounter = 0;
    uint8_t on = (pwmCounter < dutyCycle);    // 1 during ON phase, 0 during OFF phase
    LED1_LAT = on & (activeLED == 1);         // HIGH only if: ON phase AND LED1 is active
    LED2_LAT = on & (activeLED == 2);         // HIGH only if: ON phase AND LED2 is active
}
