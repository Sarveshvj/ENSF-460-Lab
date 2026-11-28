/* 
 * File:   Blink.h
 * Author: Sarvesh Vettrivelan
 */

#ifndef BLINK_H
#define BLINK_H

#include <xc.h>
#include <stdint.h>
// Blink modes passed to Blink_Start()
#define BLINK_MODE_ON  1   // ON MODE blink: LED blinks at current ADC intensity
#define BLINK_MODE_OFF 2   // OFF MODE blink: LED blinks at 100% intensity
extern volatile uint8_t adcDuty;

void Blink_Init(void);           // Setup Timer3 for 500ms
void Blink_Start(uint8_t mode);  // 1 = ON MODE blink, 2 = OFF MODE blink
void Blink_Stop(void);           // Stop blinking

#endif /* BLINK_H */
