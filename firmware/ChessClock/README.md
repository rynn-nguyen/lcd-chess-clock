# LCD Chess Clock • first integrated build

Copy firmware/ChessClock as a unit into your repo. Open ChessClock.ino in Arduino IDE. Select Uno R3 or classic Nano and use the same LiquidCrystal_I2C installation that worked in ClockHardwareTest. Verify flash and SRAM usage before uploading. The desktop tests do not test AVR memory limits or real I2C hardware.

## Hardware

Power off for wiring. Connect the backpack to 5V, GND, A4 SDA and A5 SCL. Config.h defaults to 0x27. Momentary switches connect D2 left, D3 right, D4 minus, D5 center and D6 plus to common ground. Internal pull-ups are enabled.

D7 stays unused by default. Leave the buzzer disconnected for initial testing. Only after verifying D7 and an appropriate active-high driver, set DRIVER in Config.h to 1 for a passive transducer or 2 for an active buzzer. The passive setting requires a driver suitable for the selected frequency. Do not power a 30 mA buzzer directly from D7. Settings cannot enable a disabled driver. Change TITLE in Config.h to personalize the startup name.

## Controls

- Minus and plus cycle options. Hold for accelerated repeat. Tap center to select. Hold center for 0.8 seconds to go back in most menus.
- Quick Play uses seat labels. Tracked Game asks for left and right profiles. Create at least one in Players first. Guest results are session-only. Guest vs Guest uses Quick Play.
- Players opens at New Player. Scroll to existing names. In the name editor use +/- to scroll, tap center to append, hold center for Save, Backspace, Clear, Continue or Cancel. Seven characters opens the actions automatically. Names use A-Z, digits and internal spaces.
- Select a player for statistics, rename, reset or delete. Reset and Delete default to No. Select Yes and hold center for two seconds to confirm. Other players keep their history.
- Statistics on the main menu shows rankings. Tap center to toggle wins and win percentage. +/- changes rank. Hold to leave.
- Pick a preset or Custom. For Custom choose whether players have different times. Set hours, minutes and seconds, then mode and bonus seconds. Confirm to start. Limit per clock is 9:59:59, including added increments.
- In Ready, Black presses their side to start White's clock. The first press earns no increment. For a latched rocker make sure Black's side is raised before starting. Only a new press counts. Center at Ready opens the session menu.
- During play the active separator blinks. The decimal point blinks below ten seconds. The active player ends their turn by pressing their side. Leave the rocker in position during pause.
- Press center to pause. Release and tap again to resume. While paused, +/- selects Resume, Edit time, End game or Discard game. Hold center for two seconds while paused to reset this game without scoring. Time correction edits hours, minutes and seconds for each seat. Tap through all six fields to apply, or hold to cancel. Remaining simple delay is preserved.
- After a flag, tap center. For checkmate or resignation use Pause > End game. Select the winner, draw or discard, tap center, change No to Yes and tap again. Timeout winners are suggestions because the clock cannot see the board. Only confirmed results count.
- Session score uses 1/0.5/0 scoring. Tap center to access Play again, Change time, Swap sides, Score or End session. Swap sides exchanges players and scores. Time odds remain assigned to physical seats. End session clears temporary points only.
- Settings offers Silent, Game end, Alerts and Full. Enable the 10-second warning separately for Alerts or Full. Toggle tenths independently. In Alert pattern use +/- to adjust, center to advance through duration, gap, repetitions and passive frequency. Center at Preview plays the pattern. +/- there returns to Duration. Hold center to save and exit.

## Storage and testing

This build uses EEPROM 0–767 for two alternating copies of profiles and preferences. It overwrites previous contents there as settings are saved. Bytes 768–1023 remain available for ActiveBuzzerCalibration. No automatic import. Preferences and statistics stay on the board that recorded them. In-progress games and session scores disappear on reset or power loss. Profile deletion is logical, not secure erasure.

First bench test with the buzzer disconnected

1. Start Quick Play and select Custom, equal times, 0:00:15, no bonus. Confirm both clocks start at 15 seconds.
2. Press right. Left should run. Hold right and verify the timer never switches again until left presses.
3. Pause for five seconds, resume, and let one side flag. Confirm once and check that the score increases once.
4. Start another game, manually enter a draw and verify half points. Swap sides and confirm scores follow players.
5. End the session. Create two test profiles. Record a tracked result. Power cycle after the score screen appears and check statistics.
6. Test a three-second delay versus a three-second increment. Compare elapsed time against a stopwatch before relying on long games.

Desktop test doubles in the archive's test folder emulate inputs, time, display calls and EEPROM. From the extracted root on a machine with g++ run

    g++ -std=c++11 -Itest -Ifirmware/ChessClock test/test.cpp -o clocktest
    ./clocktest

Keep test doubles outside the Arduino sketch folder.
