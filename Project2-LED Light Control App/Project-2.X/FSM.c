/*
 * File:   FSM.c
 * Author: user
 *
 * Created on November 18, 2026, 4:32 PM
 */

#include "FSM.h"
#include "IOs.h"
#include "ADC.h"
#include "UART2.h"
#include "PWM.h"
#include "Blink.h"
#include "clkChange.h"

volatile uint8_t state = ST_OFF;
volatile uint8_t transmitting = 0;

void FSM_Run(void) {
    uint32_t lastTx = 0;
    
    while (1) {
        Idle();

        // Read Potentiometer
        uint16_t adc = do_ADC();
        uint8_t pct = (uint8_t)((adc * 100UL) / 1023UL);

        // P2's Blink module expects the current ADC duty in this global variable
        adcDuty = pct;

        // Adjust brightness for ON mode and not blinking
        if (state == ST_ON_LED1 || state == ST_ON_LED2) {
            PWM_SetDuty(pct);
        }

        uint8_t e = ioEvents;
        if (e == 0) continue;

        // PB1: Toggle ON/OFF or swap LEDs
        if (e & EVT_PB1_CLICK) {
            ioEvents &= ~EVT_PB1_CLICK;
            if (state == ST_OFF) {
                state = ST_ON_LED1;
                PWM_SetActiveLED(1);
                PWM_SetDuty(pct);
                newClk(8);
            } else {
                Blink_Stop();
                PWM_Stop();
                transmitting = 0;
                state = ST_OFF;
                newClk(32);
            }
        }
        if (e & EVT_PB1_LONG) {
            ioEvents &= ~EVT_PB1_LONG;
            if (state == ST_ON_LED1)      { state = ST_ON_LED2; PWM_SetActiveLED(2); }
            else if (state == ST_ON_LED2) { state = ST_ON_LED1; PWM_SetActiveLED(1); }
        }

        // PB2: Toggle Blink Mode
        if (e & EVT_PB2_CLICK) {
            ioEvents &= ~EVT_PB2_CLICK;
            if (state == ST_ON_LED1 || state == ST_ON_LED2) {
                Blink_Start(BLINK_MODE_ON);
                state = ST_BLINK_ON;
            } else if (state == ST_BLINK_ON) {
                Blink_Stop();
                PWM_SetDuty(pct);
                state = (activeLED == 1) ? ST_ON_LED1 : ST_ON_LED2;
            } else if (state == ST_OFF) {
                newClk(8);
                state = ST_BLINK_OFF;
                PWM_SetActiveLED(1);
                Blink_Start(BLINK_MODE_OFF);
            } else if (state == ST_BLINK_OFF) {
                Blink_Stop();
                PWM_Stop();
                state = ST_OFF;
                newClk(32);
            }
        }

        // PB3: toggle UART transmission flag
        if (e & EVT_PB3_CLICK) {
            ioEvents &= ~EVT_PB3_CLICK;
            if (state == ST_ON_LED1 || state == ST_ON_LED2 || state == ST_BLINK_ON) {
                transmitting ^= 1;
            } else {
                transmitting = 0;
            }
        }

        // Send UART Data (>2Hz, set to 10Hz)
        if (transmitting && (g_msTick - lastTx >= 100)) {
            lastTx = g_msTick;
            uint8_t outPct;
            
            // Calculate transmitted intensity (0 if in OFF phase of blink)
            if (state == ST_BLINK_ON) 
                outPct = (dutyCycle > 0) ? pct : 0;
            else if (state == ST_BLINK_OFF)
                outPct = (dutyCycle > 0) ? 100 : 0;
            else if (state == ST_ON_LED1 || state == ST_ON_LED2)
                outPct = pct;
            else
                outPct = 0;
            
            // Use P3's SendData function
            SendData(outPct, adc);
        }
    }
}