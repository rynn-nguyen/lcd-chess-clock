# LCD Chess Clock

A compact, 3D-printable digital chess clock built around an Arduino Nano, a 1602A character LCD, and a mechanical rocker button with optional magnetic retention.

## Planned Features

* Compact enclosure
* Magnetic rocker mechanism
* Customizable time controls
* Configurable buzzer notifications



\## Development Tools



Standalone Arduino sketches for component testing, hardware validation and troubleshooting.



| Tool | Description |

|---|---|

| \[Active Buzzer Calibration](tools/ActiveBuzzerCalibration/) | Configure and compare active buzzer notification patterns with persistent EEPROM presets. |

| \[Clock Hardware Test](tools/ClockHardwareTest/) | Verify integrated LCD operation and all five button inputs. |

| \[LCD Signal Tester](tools/LCDSignalTester/) | Diagnose individual LCD data and control connections without removing the installed jumper wires. |

| \[LCD Test](tools/LCDTest/) | Verify basic LCD initialization and character display. |

| \[Button Test](tools/ButtonTest/) | Test button inputs, debouncing and press detection independently. |



\## Troubleshooting



See the \[troubleshooting guide](docs/troubleshooting.md) for common hardware issues and diagnostic procedures.

