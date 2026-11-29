#ifndef FSM_H
#define	FSM_H

#include <xc.h>
#include <stdint.h>

#define ST_OFF        0
#define ST_ON_LED1    1
#define ST_ON_LED2    2
#define ST_BLINK_ON   3
#define ST_BLINK_OFF  4

extern volatile uint8_t state;
extern volatile uint8_t transmitting;

void FSM_Run(void);

#endif