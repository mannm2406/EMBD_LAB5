#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "tm4c123gh6pm.h"
/**
 * main.c
 */

#define ENABLE (1<<0)
#define CLOCK_SEL (1 << 2)
#define COUNT_FLAG (1 << 16)

#define STCTRL (*((volatile uint32_t *)0xE000E010))
#define STRELOAD (*((volatile uint32_t *)0xE000E014))
#define STCURRENT (*((volatile uint32_t *)0xE000E018))


#define RED_LED 0x2
#define BLUE_LED 0x4

#define SW1 0x10
#define SW2 0x01


int main(void)
{
    // Setting up PORT F
    SYSCTL_RCGC2_R |=   0x00000020;      // ENABLE CLOCK TO GPIOF
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // UNLOCK COMMIT REGISTER
    GPIO_PORTF_CR_R   = 0x1F;            // MAKE PORTF0 CONFIGURABLE
    GPIO_PORTF_DEN_R  = 0x1F;            // SET PORTF PINS 4 PIN
    GPIO_PORTF_DIR_R  = 0x0E;            // SET PORTF4 PIN AS INPUT USER SWITCH PIN
    GPIO_PORTF_PUR_R  = 0x11;            // PORTF4 IS PULLED UP

    GPIO_PORTF_DATA_R = 0x0;             // LED OFF

    //SETUP SYSTICK
    STRELOAD = 16777000;
    STCTRL |= CLOCK_SEL;

    int x;
    // main loop
    while(1){
        STCTRL |= ENABLE;
        x = 0;
        while(x == 0){
            x = STCTRL & COUNT_FLAG;

            if(!(GPIO_PORTF_DATA_R & SW2)){
                GPIO_PORTF_DATA_R |= BLUE_LED;
            }
            else{
                GPIO_PORTF_DATA_R &= ~BLUE_LED;
            }
        }

        GPIO_PORTF_DATA_R ^= RED_LED;

        //disable timer
        STCTRL &= ~ENABLE;
        STCURRENT = 0x0;
//        STRELOAD = 3636363;
    }


    return 0;
}
