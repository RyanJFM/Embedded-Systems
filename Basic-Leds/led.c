#include <avr/io.h>
#include <util/delay.h>

#define BLINK_DELAY_MS 500

int main(void)
{
    // Configure PB5 as output
    DDRB = DDRB | (1 << 5);

    while (1)
    {
        // Turn LED ON
        PORTB = PORTB | (1 << 5);

        _delay_ms(BLINK_DELAY_MS);

        // Turn LED OFF
        PORTB = PORTB & ~(1 << 5);

        _delay_ms(BLINK_DELAY_MS);
    }
}
