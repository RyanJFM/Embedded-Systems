#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/delay.h>

#define BUTTON_A_MASK (1 << PD2)
#define BUTTON_B_MASK (1 << PD3)
#define LED_MASK      0x3F
#define DEBOUNCE_MS   25

volatile uint8_t button_a_pending = 0;
volatile uint8_t button_b_pending = 0;

ISR(INT0_vect)
{
    EIMSK &= ~(1 << INT0);
    button_a_pending = 1;
}

ISR(INT1_vect)
{
    EIMSK &= ~(1 << INT1);
    button_b_pending = 1;
}

int main(void)
{
    uint8_t number = 0;

    // Configure PB0-PB5 as outputs
    DDRB |= LED_MASK;

    // Initially turn all LEDs OFF
    PORTB &= ~LED_MASK;#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/delay.h>

#define BUTTON_A_MASK (1 << PD2)
#define BUTTON_B_MASK (1 << PD3)
#define LED_MASK      0x3F
#define DEBOUNCE_MS   25

volatile uint8_t button_a_pending = 0;
volatile uint8_t button_b_pending = 0;

ISR(INT0_vect)
{
    EIMSK &= ~(1 << INT0);
    button_a_pending = 1;
}

ISR(INT1_vect)
{
    EIMSK &= ~(1 << INT1);
    button_b_pending = 1;
}

int main(void)
{
    uint8_t number = 0;

    // Configure PB0-PB5 as outputs
    DDRB |= LED_MASK;

    // Initially turn all LEDs OFF
    PORTB &= ~LED_MASK;

    // Configure PD2 and PD3 as inputs
    DDRD &= ~(BUTTON_A_MASK | BUTTON_B_MASK);

    // Enable internal pull-up resistors
    PORTD |= (BUTTON_A_MASK | BUTTON_B_MASK);

    // Configure INT0 and INT1 for falling-edge triggering
    EICRA |= (1 << ISC01) | (1 << ISC11);

    EICRA &= ~((1 << ISC00) | (1 << ISC10));

    // Clear pending interrupt flags
    EIFR = (1 << INTF0) | (1 << INTF1);

    // Enable INT0 and INT1
    EIMSK |= (1 << INT0) | (1 << INT1);

    // Enable global interrupts
    sei();

    while (1)
    {
        if (button_a_pending)
        {
            _delay_ms(DEBOUNCE_MS);

            if (!(PIND & BUTTON_A_MASK))
            {
                number = (number << 1) & LED_MASK;

                PORTB = (PORTB & ~LED_MASK) | number;
            }

            button_a_pending = 0;

            EIFR = (1 << INTF0);
            EIMSK |= (1 << INT0);
        }

        if (button_b_pending)
        {
            _delay_ms(DEBOUNCE_MS);

            if (!(PIND & BUTTON_B_MASK))
            {
                number = ((number << 1) | 1) & LED_MASK;

                PORTB = (PORTB & ~LED_MASK) | number;
            }

            button_b_pending = 0;

            EIFR = (1 << INTF1);
            EIMSK |= (1 << INT1);
        }
    }
}


    // Configure PD2 and PD3 as inputs
    DDRD &= ~(BUTTON_A_MASK | BUTTON_B_MASK);

    // Enable internal pull-up resistors
    PORTD |= (BUTTON_A_MASK | BUTTON_B_MASK);

    // Configure INT0 and INT1 for falling-edge triggering
    EICRA |= (1 << ISC01) | (1 << ISC11);

    EICRA &= ~((1 << ISC00) | (1 << ISC10));

    // Clear pending interrupt flags
    EIFR = (1 << INTF0) | (1 << INTF1);

    // Enable INT0 and INT1
    EIMSK |= (1 << INT0) | (1 << INT1);

    // Enable global interrupts
    sei();

    while (1)
    {
        if (button_a_pending)
        {
            _delay_ms(DEBOUNCE_MS);

            if (!(PIND & BUTTON_A_MASK))
            {
                number = (number << 1) & LED_MASK;

                PORTB = (PORTB & ~LED_MASK) | number;
            }

            button_a_pending = 0;

            EIFR = (1 << INTF0);
            EIMSK |= (1 << INT0);
        }

        if (button_b_pending)
        {
            _delay_ms(DEBOUNCE_MS);

            if (!(PIND & BUTTON_B_MASK))
            {
                number = ((number << 1) | 1) & LED_MASK;

                PORTB = (PORTB & ~LED_MASK) | number;
            }

            button_b_pending = 0;

            EIFR = (1 << INTF1);
            EIMSK |= (1 << INT1);
        }
    }
}
