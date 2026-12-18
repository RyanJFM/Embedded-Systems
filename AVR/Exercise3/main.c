#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/delay.h>

#define BUTTON_MASK (1 << PD2)
#define LED_MASK    0x3F
#define DEBOUNCE_MS 25

volatile uint8_t release_pending = 0;

ISR(INT0_vect)
{
    EIMSK &= ~(1 << INT0);

    release_pending = 1;
}

int main(void)
{
    uint8_t count = 0;

    // Configure PB0-PB5 as outputs
    DDRB |= LED_MASK;

    // Initially turn all LEDs OFF
    PORTB &= ~LED_MASK;

    // Configure PD2 as input
    DDRD &= ~BUTTON_MASK;

    // Enable internal pull-up resistor
    PORTD |= BUTTON_MASK;

    // Configure INT0 for rising-edge triggering
    EICRA |= (1 << ISC01) | (1 << ISC00);

    // Clear pending interrupt flag
    EIFR = (1 << INTF0);

    // Enable INT0
    EIMSK |= (1 << INT0);

    // Enable global interrupts
    sei();

    while (1)
    {
        if (release_pending)
        {
            _delay_ms(DEBOUNCE_MS);

            if (PIND & BUTTON_MASK)
            {
                count = (count + 1) & LED_MASK;

                PORTB = (PORTB & ~LED_MASK) | count;
            }

            release_pending = 0;

            // Clear pending interrupt flag
            EIFR = (1 << INTF0);

            // Enable INT0 again
            EIMSK |= (1 << INT0);
        }
    }
}