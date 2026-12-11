#include <avr/io.h>
#include <util/delay.h>

#define LED_MASK ((1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB3))

int main(void)
{
    DDRB |= LED_MASK;  // Set D8–D11 as outputs.

    while (1) {
        PORTB |= LED_MASK;   // Turn all four on.
        _delay_ms(500);

        PORTB &= ~LED_MASK;  // Turn all four off.
        _delay_ms(500);
    }
}