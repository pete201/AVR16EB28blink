/*
 * File:   newavr-main.c
 * Author: Peter
 *
 * 28pin AVR16EB28
 * flashes LED on pin PD5(11) with switch to gnd on pin PD6(12)
 */


#include <avr/io.h>
#include <avr/interrupt.h>

int main(void) {
    PORTD.DIRSET = PIN5_bm; // LED pin as output. PIN5_bitmask avoids upsetting other bits
    PORTD.PIN6CTRL = PORT_PULLUPEN_bm | PORT_ISC_BOTHEDGES_gc;  //enable pull-ups on switch and IRQ (RISING | FALLING | BOTHEDGES)
    sei();  // enables global interrupts
            
    while (1) {
        
    }
}

ISR(PORTD_PORT_vect){
    // firstly we need to clear interrupts
    // writing a '1' to a bit in INTFLAGS resets the int flag
    // so first read the register to find which bits are set to '1'
    // then write it back which writes a 1 to each bit that was set
    uint8_t intflags = PORTD.INTFLAGS;
    PORTD.INTFLAGS = intflags;
    
    // then if switch is pressed, set LED on (PD5 LOW)
    if(!(PORTD.IN & PIN6_bm)){
        PORTD.OUTCLR = PIN5_bm; //OUTCLR sets pin LOW
    } else {
        PORTD.OUTSET = PIN5_bm; //OUTSET sets pin HIGH
    }
}