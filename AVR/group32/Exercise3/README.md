## configarations

- 6 LEDs connected to Arduino Nano pins PB0–PB5.
- 1 push button connected to PD2 (D2).
- An internal pull-up resistor enabled for the button.
- An external interrupt (INT0) configured to detect the button's release.

Every time we press and release the button, the program increments a counter and displays its binary value using the six LEDs.

| Button releases | Counter | LEDs (PB5 → PB0) |
|---:|---:|---|
| 0 | 0 | `000000` |
| 1 | 1 | `000001` |
| 2 | 2 | `000010` |
| 3 | 3 | `000011` |
| 4 | 4 | `000100` |
| 5 | 5 | `000101` |
| 6 | 6 | `000110` |

## How the button works
Because we enable the internal pull-up resistor, the button behaves like this 

> [!IMPORTANT]
> we configure the interrupt to trigger on a rising edge.

## Header files

```c
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/delay.h>
```

**#include <avr/io.h>** : Provides access to AVR hardware registers.
For example:
- DDRB
- PORTB
- PIND
- EICRA
- EIMSK
Without this header, the compiler wouldn't know what these hardware register names represent.

**#include <avr/interrupt.h>** : Provides interrupt-related functionality.

We need it for:
- ISR() — defining an interrupt service routine.
- sei() — enabling global interrupts.

**#include <stdint.h>** : Provides fixed-width integer types.

For example:
```c
uint8_t count = 0;
```
uint8_t means an unsigned integer that occupies exactly 8 bits.

Its range is:
```
0 to 255
```

**#include <util/delay.h>** : Provides delay functions.
We use:
```c
_delay_ms(25);
```
This pauses the program for approximately 25 milliseconds.

## Preprocessor definitions
```c
#define BUTTON_MASK (1 << PD2)
#define LED_MASK    0x3F
#define DEBOUNCE_MS 25
```
These are constants defined using **#define**<br>
The preprocessor replaces these names with their corresponding <br>values<>before compilation.<br>

**BUTTON_MASK**<br>
```c
#define BUTTON_MASK (1 << PD2)
```
First, remember that:
```c
PD2 = 2
```
The expression:
```c
1 << PD2
```
means shift the binary number 1 two positions to the left.
```
00000001
       ↓
00000100
```

Therefore:
```c
BUTTON_MASK = 00000100
```