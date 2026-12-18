```c
#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

#define BUTTON_MASK (1 << PD7)
#define LED_MASK    0x3F
#define DEBOUNCE_MS 25

int main(void)
{
    uint8_t count = 0;

    // Configure PB0-PB5 as outputs
    DDRB |= LED_MASK;

    // Initially turn all LEDs OFF
    PORTB &= ~LED_MASK;

    // Configure PD7 as input
    DDRD &= ~BUTTON_MASK;

    // Enable internal pull-up resistor
    PORTD |= BUTTON_MASK;

    while (1)
    {
        if (!(PIND & BUTTON_MASK))
        {
            _delay_ms(DEBOUNCE_MS);

            if (!(PIND & BUTTON_MASK))
            {
                count = (count + 1) & LED_MASK;

                PORTB = (PORTB & ~LED_MASK) | count;

                while (!(PIND & BUTTON_MASK));

                _delay_ms(DEBOUNCE_MS);
            }
        }
    }
}
```