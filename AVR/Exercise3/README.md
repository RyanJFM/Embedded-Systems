# This program is a simple example of GPIO programming using AVR C.

## hardware

### LEDs
| Arduino Nano pin | AVR pin | Connection |
|---|---|---|
| D8 | PB0 | Resistor - LED - GND |
| D9 | PB1 | Resistor - LED - GND |
| D10 | PB2 | Resistor - LED - GND |
| D11 | PB3 | Resistor - LED - GND |
| D12 | PB4 | Resistor - LED - GND |
| D13 | PB5 | Resistor - LED - GND |

Push button
| Button terminal | Connection |
|---|---|
| One side | D2 (PD2) |
| Opposite side | GND |

> [!IMPORTANT]
> We don't need an external pull-up resistor because we're using the microcontroller's internal pull-up resistor.

## button's active-low input.

we use a internal pull up resistor no? so no floating state its **HIGH** (5V) when the button is not pressed<br>
and **LOW** (0V) when the button is pressed<br>

## code

### Header files
```c
#include <avr/io.h>
#include <stdint.h>
```

```c
avr/io.h
```
This gives us access to the ATmega328P hardware registers.<br>
For example:
- DDRB
- PORTB
- DDRD
- PORTD
- PIND

Without this header, we wouldn't be able to directly configure and control the microcontroller's pins using these register names.<br>

```c
stdint.h
```
Provides standard integer types.<br>

For example:
```
uint8_t
```
This represents an unsigned 8-bit integer.<br>

Its range is:<br>

0 <= x <= 255

### Define masks

```c
#define BUTTON_MASK (1 << PD2)
#define LED_MASK    0x3F
```

**A. BUTTON_MASK**
```c
#define BUTTON_MASK (1 << PD2)
```
PD2 represents bit number 2.<br>

The expression:
```c
1 << PD2
```
means shifting binary 1 two positions to the left.<br>
```
00000001
    << 2
--------
00000100
```

Therefore:
```
BUTTON_MASK = 00000100
```
> [!NOTICE]
> We use this mask to manipulate or read only PD2.

so..<br>
```c
BUTTON_MASK = 00000100
```

**B. LED_MASK**
```c
#define LED_MASK 0x3F
```
*0x3F* is hexadecimal.<br>

Converting it into binary:
```
0x3F = 00111111
```
Notice that the six least significant bits are 1.<br>

These correspond to:
```
PB7 PB6 PB5 PB4 PB3 PB2 PB1 PB0
 0   0   1   1   1   1   1   1
```
> [!NOTICE]
> We are selecting PB0–PB5 because those are connected to our six LEDs.

## AVR registers

AVR microcontrollers use registers to control their input/output pins.<br>
There are three important GPIO registers:<br>
| Register | Function |
|---|---|
| DDRx | Configures pin direction |
| PORTx | Controls output voltage or enables pull-up |
| PINx | Reads the actual input state |

> [!NOTICE]
> The x represents the port.
> For example, Port B uses DDRB, PORTB and PINB.

## DDR – Data Direction Register

Controls whether a pin is an input or output.<br>

| Bit | Configuration |
|---|---|
| 0 | Input |
| 1 | Output |

For example:<br>
```c
DDRB = 0b00111111;
```
Configures:
- PB0–PB5 as outputs.
- PB6–PB7 as inputs.

**PIN – Input Register**<br>
Reads the actual electrical state of the pins.<br>

For example:
```c
PIND
```
Reads the eight physical pins of Port D.

## Configure the LEDs
Our code:
``c
DDRB |= LED_MASK;
```
Let's break this down.<br>

We know:
```c
LED_MASK = 00111111
```
The |= operator is equivalent to:
```c
DDRB = DDRB | LED_MASK;
```

Bitwise OR
| A | B | A OR B |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 1 |
<br>

**Configure the LEDs**<br>
Our code:
```c
DDRB |= LED_MASK;
```
Let's break this down.<br>

We know:
```c
LED_MASK = 00111111
```
The |= operator is equivalent to:
```c
DDRB = DDRB | LED_MASK;
```
Bitwise OR follows this truth table:
| A | B | A OR B |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 1 |
<br>
Let's assume DDRB initially contains:<br>
```
DDRB      = 00000000
LED_MASK  = 00111111
            --------
Result    = 00111111
```
Now:
```
PB0 = OUTPUT
PB1 = OUTPUT
PB2 = OUTPUT
PB3 = OUTPUT
PB4 = OUTPUT
PB5 = OUTPUT
```
All six LED pins are configured as outputs.<br>
Next:
```c
PORTB &= ~LED_MASK;
```
This clears the six LED output bits.<br>

Let's understand:
```c
LED_MASK  = 00111111
~LED_MASK = 11000000
```
The ~ operator performs bitwise **NOT**<br>

Then:
```c
PORTB = PORTB & ~LED_MASK;
```
**The AND operation clears PB0–PB5 while preserving PB6–PB7**<br>

Therefore, all six LEDs start OFF.

## Configure the push button

Now we configure PD2.<br>
First:
```c
DDRD &= ~BUTTON_MASK;
```
*We want PD2 to be an input*

Remember:
```c
BUTTON_MASK  = 00000100
~BUTTON_MASK = 11111011
```
We perform:
```c
DDRD = DDRD & ~BUTTON_MASK;
```
This clears bit 2 of DDRD.<br>

Therefore:
```c
PD2 = INPUT
```

**Next:**
```c
PORTD |= BUTTON_MASK;
```

> [!IMPORTANT]
Since PD2 is already configured as an input, setting its PORTD bit to 1 enables the **internal pull-up** resistor.<br>

Therefore:
```c
PD2 = INPUT WITH INTERNAL PULL-UP
```
Now our button can be read reliably.<br>

## the infinite loop

Now we reach the actual functionality.
```c
while (1)
{ ... }
```

This creates an infinite loop.Because we want to continuously monitor the button. This technique is called **polling**

**Step 1: Read the button** <br>
```c
if ((PIND & BUTTON_MASK) == 0)
```
Let's understand this expression carefully.<br>

First:
```c
PIND & BUTTON_MASK
```
*Reads the input register and isolates PD2.*<br>

Suppose the button is released.<br>
```
PIND        = 00000100
BUTTON_MASK = 00000100
              --------
Result      = 00000100
```

*Now the button is pressed*<br>
```
PIND        = 00000000
BUTTON_MASK = 00000100
              --------
Result      = 00000000
```
Next:
```c
== 0
```
Checks whether the result is zero.<br>

Therefore:
- Button pressed → condition TRUE.
- Button released → condition FALSE.

> [!NOTICE]
> we're checking for zero because our button is active-low.

Step 2: Turn ON the LEDs
```c
PORTB |= LED_MASK;
```
This executes when the button is pressed.<br>

We already know:
```c
LED_MASK = 00111111
```
The **OR** operation sets all six LED bits to 1.

For example:
```
PORTB      = 00000000
LED_MASK   = 00111111
             --------
Result     = 00111111
```

All six output pins become HIGH.<br>

Therefore, all six LEDs turn ON.<br>
Step 3: Turn OFF the LEDs
```c
else
{
    PORTB &= ~LED_MASK;
}
```
This executes when the button is released.<br>

We clear all six LED bits.
```
PORTB      = 00111111
~LED_MASK  = 11000000
             --------
Result     = 00000000
```
**All six LEDs turn OFF**


The output should be:
```
000000 → 000001 → 000010 → 000011
       → 000100 → 000101 → 000110
       → 000111 → 001000 ...
```

The bitwise operations are actually what make this possible. Let's look at the two important statements.

1. Where does the binary counting happen?
```c
count = (count + 1) & LED_MASK;
```
Let's break it down.

Initially:
```c
uint8_t count = 0;
```
So:
```c
count = 00000000
```
Every time the button is released, we execute:
```c
count + 1
```
This increments the counter.