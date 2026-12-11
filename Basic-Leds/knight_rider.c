#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

#define LED_A (1 << PB0)
#define LED_B (1 << PB1)
#define LED_C (1 << PB2)
#define LED_D (1 << PB3)
#define LED_MASK (LED_A | LED_B | LED_C | LED_D)

int main(void)
{
    const uint8_t pattern[] = {LED_A, LED_B, LED_C, LED_D, LED_C, LED_B};

    DDRB |= LED_MASK;

    while (1) {
        for (uint8_t i = 0; i < sizeof(pattern); i++) {
            PORTB = (PORTB & ~LED_MASK) | pattern[i];
            _delay_ms(200);
        }
    }
}