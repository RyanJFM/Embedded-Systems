#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#define LED_MASK 0x3F

int main(void)
{
    // Configure PB0-PB5 as outputs
    DDRB |= LED_MASK;

    while (1)
    {
        // Turn ON all six LEDs
        PORTB |= LED_MASK;

        _delay_ms(1000);

        // Turn OFF all six LEDs
        PORTB &= ~LED_MASK;

        _delay_ms(1000);
    }
}