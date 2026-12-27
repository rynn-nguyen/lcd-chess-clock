\# Buzzer Calibration



A standalone Arduino utility for experimenting with active buzzer

notification patterns through the Serial Monitor.



Developed to select notification sounds for the chess clock

without repeatedly modifying and uploading firmware.



\## Features



\- Adjustable pulse duration, interval and repetition count

\- Software-generated pulse-width modulation

\- Configurable modulation frequency and duty cycle

\- Nine persistent EEPROM preset slots

\- Independent preset playback and editing

\- Nonblocking playback

\- Built-in LED output for diagnostics



\## Hardware



\- Arduino Uno R3 or classic Arduino Nano

\- Active buzzer

\- Suitable buzzer driver circuit

\- USB cable



\## Pin configuration



| Pin | Function |

| --- | --- |

| D7 | Buzzer control signal |

| D13 | Built-in diagnostic LED |



Verify the buzzer's voltage and current requirements before

connecting it. Use a suitable transistor driver if the buzzer

exceeds the GPIO current rating.



\## Getting started



1\. Open BuzzerCalibration.ino in Arduino IDE.

2\. Select the appropriate board and port.

3\. Upload the sketch.

4\. Open Serial Monitor.

5\. Set the baud rate to 9600.

6\. Select Newline as the line ending.

7\. Enter `help` to display available commands.



\## Commands



| Command | Description |

| --- | --- |

| d 20 | Set pulse duration in milliseconds |

| g 200 | Set gap in milliseconds |

| r 3 | Set repetition count |

| f 250 | Set modulation frequency in Hz |

| w 30 | Set duty cycle percentage |

| t 300 | Set total modulation duration in milliseconds |

| p | Preview normal playback |

| m | Preview modulated playback |

| s | Display current settings |

| s1–s9 | Save current settings |

| p s1 | Preview a saved normal pattern |

| m s1 | Preview a saved modulated pattern |

| l s1 | Load a preset for editing |

| list | Display saved presets |

| x | Stop playback |

| help | Display available commands |



\## Example



Save a three-pulse notification:



```text

d 20

g 200

r 3

s1

```



Preview the saved notification:



```text

p s1

```



\## Persistent storage



Presets are stored in EEPROM and retained between power cycles.

The most recently saved preset is restored on startup.



The utility reserves the final 256 bytes of EEPROM.

Saving to an occupied slot overwrites its previous settings.



\## Limitations



\- Modulation is software-generated, so timing is approximate.

\- Modulation controls the power delivered to the active buzzer.

&#x20; Its internal oscillator determines the native pitch.

\- Hardware compatibility depends on the buzzer and driver circuit.



\## Status



Experimental — hardware validation in progress.

