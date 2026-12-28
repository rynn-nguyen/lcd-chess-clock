\# Clock Hardware Test



A standalone Arduino diagnostic utility for verifying the LCD, player buttons, settings buttons, and optional buzzer before installing the chess clock firmware.



\## Features



\- Automatic I2C device scanning

\- Automatic LCD backpack address detection

\- LCD character and initialization testing

\- Independent monitoring of five digital inputs

\- Software debouncing

\- Button press and release detection

\- Simultaneous button detection

\- Individual button press counters

\- Optional buzzer testing

\- Serial Monitor diagnostics



\## Hardware



\- Arduino Uno R3 or classic Arduino Nano

\- 1602A character LCD

\- PCF8574-compatible I2C LCD backpack

\- Five normally open momentary push buttons

\- Optional active buzzer with suitable driver circuit

\- Jumper wires

\- USB cable



\## Required Libraries



\- Wire (included with the Arduino AVR platform)

\- LiquidCrystal\_I2C



The LCD library must support `init()` and `backlight()`.



\## Wiring



\### LCD



| I2C Backpack | Arduino |

|---|---|

| GND | GND |

| VCC | 5V |

| SDA | A4 |

| SCL | A5 |



\### Buttons



| Button | Arduino Pin | Other Terminal |

|---|---|---|

| Left player | D2 | GND |

| Right player | D3 | GND |

| Minus | D4 | GND |

| Center | D5 | GND |

| Plus | D6 | GND |



All buttons use internal pull-up resistors through `INPUT\_PULLUP`. External pull-up resistors are unnecessary.



| Button State | Digital Reading |

|---|---|

| Released | HIGH |

| Pressed | LOW |



\### Optional Buzzer



| Component | Arduino Pin |

|---|---|

| Buzzer driver control | D7 |



Buzzer testing is disabled by default. Enable it only after verifying the buzzer's electrical requirements and installing a suitable active-high driver circuit.



```cpp

const bool BUZZER\_ENABLED = true;

```



\## Getting Started



1\. Connect the hardware according to the wiring tables.

2\. Open `ClockHardwareTest.ino` in Arduino IDE.

3\. Install the required libraries.

4\. Select the appropriate board and serial port.

5\. Upload the sketch.

6\. Open Serial Monitor at 9600 baud.

7\. Verify the LCD startup sequence.

8\. Test each button individually.



\## LCD Output



During startup, the LCD displays a character test.



```text

Rynn's Clock

LCD TEST 1234567

```



After two seconds, the LCD displays the button monitoring interface.



```text

Press a button

L R - C +

```



Pressing the left player button produces:



```text

LEFT

\* R - C +

```



An asterisk indicates a pressed button.



Pressing multiple buttons simultaneously produces:



```text

MULTIPLE PRESSED

\* \* - C +

```



\## Serial Monitor Commands



| Command | Description |

|---|---|

| `s` | Display button states and press counters |

| `r` | Reset all button press counters |

| `b` | Test the optional buzzer |

| `i` | Rescan the I2C bus |

| `h` | Display available commands |



\## Example Serial Output



```text

\[3250 ms] LEFT PRESSED | Count: 1

\[3560 ms] LEFT RELEASED

```



Timestamps represent milliseconds elapsed since the Arduino started running the sketch.



\## Validation Checklist



\- \[ ] LCD backpack detected on the I2C bus

\- \[ ] Both LCD rows display readable characters

\- \[ ] Each button registers the correct input

\- \[ ] Ten physical presses produce ten recorded presses

\- \[ ] Holding a button registers only one press

\- \[ ] Simultaneous presses are detected

\- \[ ] No unexpected button events occur while idle

\- \[ ] Optional buzzer operates correctly, if installed



\## Troubleshooting



| Symptom | Possible Cause |

|---|---|

| No I2C devices detected | Incorrect SDA/SCL wiring, poor contact, or missing power |

| Backlight on but no text | Incorrect contrast, initialization failure, or LCD wiring fault |

| Solid rectangles | LCD controller initialization or communication failure |

| Random characters | Incorrect data connections or unreliable contacts |

| Button permanently pressed | Incorrect switch orientation or short to ground |

| Multiple events per press | Contact bounce or unreliable wiring |

| No buzzer output | Buzzer disabled or incorrect driver wiring |



For individual LCD data and control signal testing, see \[LCD Signal Tester](../LCDSignalTester/).



\## Limitations



Detecting an I2C address confirms that a device responds on the bus. It does not independently verify successful communication between the backpack and LCD controller.



This utility tests hardware functionality independently of the chess clock's gameplay logic.

