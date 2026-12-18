#include <avr/io.h>
#include <stdint.h>

#define BUTTON_MASK (1 << PD2)
#define LED_MASK    0x3F

int main(void)
{
    // Configure PB0-PB5 as outputs
    DDRB |= LED_MASK;

    // Start with all LEDs OFF
    PORTB &= ~LED_MASK;

    // Configure PD2 as input
    DDRD &= ~BUTTON_MASK;

    // Enable internal pull-up resistor
    PORTD |= BUTTON_MASK;

    while (1)
    {
        // Check if button is pressed
        if ((PIND & BUTTON_MASK) == 0)
        {
            PORTB |= LED_MASK;   // All LEDs ON
        }
        else
        {
            PORTB &= ~LED_MASK;  // All LEDs OFF
        }
    }
}