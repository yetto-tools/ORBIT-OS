ORBIT OS 2.0 – ESP32-C3 SuperMini Handheld

Full tutorial on my TT: www.tiktok.com/@gpiox46

ORBIT OS is a DIY handheld gaming console based on the ESP32-C3. It features a 128x64 I2C OLED display (SSD1306 or SH1106), five control buttons (or a 4x4 matrix keypad), a buzzer and eight built-in games.

Features:
ESP32-C3 SuperMini microcontroller board (native ESP-IDF firmware).
128×64 I2C OLED display (SSD1306 by default, SH1106 supported).
8 built-in games.
Five physical control buttons, or a 4x4 matrix keypad (branch feature/keypad).
Buzzer sound effects.
3000 mAh Li-Ion battery.
TP4056 battery charging module.

4056 charging current is configured using its PROG resistor.
The resistor value must be selected according to the battery manufacturer's maximum permitted charging current and the TP4056 module's specifications.
Different batteries may require different charging currents and therefore different PROG resistor values.
Do not assume that the resistor supplied with the module is suitable for every battery.
Step-up voltage converter.

Wiring Diagram:
<img width="1024" height="1536" alt="image" src="https://github.com/user-attachments/assets/56a003e1-5b96-4935-9e56-561c6b591aa4" />

Safety Notes:
Always check the battery manufacturer's charging specifications.
Verify the TP4056 PROG resistor before charging the battery.
Set the step-up converter to 5V before connecting the ESP32.
Never connect 5V directly to an ESP32 GPIO.
Check that the OLED's SDA and SCL pull-ups do not pull the I2C lines to 5V. ESP32-C3 GPIOs are not 5V tolerant.
The battery, charger, converter and ESP32 must have a common electrical ground.
A standard TP4056 module does not necessarily provide proper load sharing. Avoid operating the handheld while charging unless the power circuit supports simultaneous charging and operation.
Use a TP4056 module with suitable battery protection, or provide separate protection against over-discharge.

Pin map (ESP32-C3 SuperMini):
OLED SDA: GPIO8 | OLED SCL: GPIO9 | I2C address 0x3C (the default I2C pins of the board)
Buzzer: GPIO5 (passive buzzer: + to GPIO5, - to GND)

Controls, option A - five buttons (default, branch main):
UP: GPIO21 | LEFT: GPIO20 | DOWN: GPIO10 | RIGHT: GPIO1 | CENTER: GPIO2
Each button connects its GPIO to GND. The firmware enables the internal pull-ups; an external 10 kOhm pull-up to 3V3 per button is optional (it is drawn in the diagram).

Controls, option B - 4x4 matrix keypad (branch feature/keypad, USE_KEYPAD = 1):
Rows R1-R4: GPIO6, 7, 10, 20 (outputs) | Columns C1-C4: GPIO0, 1, 3, 4 (inputs with internal pull-up)
Keys: 2 = UP, 4 = LEFT, 8 = DOWN, 6 = RIGHT, 5 = CENTER. No resistors or diodes are needed.
Check the pin order of your keypad connector (usually R1 R2 R3 R4 C1 C2 C3 C4).

Diagrams (pictorial assembly drawings; click an image to open it full size):

Five buttons, OLED and buzzer (docs/orbit-os-esp32c3.svg):
<a href="docs/orbit-os-esp32c3.svg"><img src="docs/orbit-os-esp32c3.svg" alt="ORBIT OS assembly diagram with five buttons" width="100%"></a>

4x4 keypad, OLED and passive buzzer (docs/orbit-os-esp32c3-keypad.svg, branch feature/keypad):
<a href="docs/orbit-os-esp32c3-keypad.svg"><img src="docs/orbit-os-esp32c3-keypad.svg" alt="ORBIT OS assembly diagram with 4x4 keypad" width="100%"></a>

4x4 keypad, OLED and electromagnetic buzzer with a 2N2222 transistor (docs/orbit-os-esp32c3-keypad-npn.svg, branch feature/keypad):
<a href="docs/orbit-os-esp32c3-keypad-npn.svg"><img src="docs/orbit-os-esp32c3-keypad-npn.svg" alt="ORBIT OS assembly diagram with keypad and transistor-driven buzzer" width="100%"></a>

Board pinout (docs/pinout-esp32-c3-supermini.svg):
<a href="docs/pinout-esp32-c3-supermini.svg"><img src="docs/pinout-esp32-c3-supermini.svg" alt="ESP32-C3 SuperMini pinout" width="60%"></a>

Buzzer note: the firmware plays tones and melodies with tone() (LEDC PWM), so it needs a PASSIVE buzzer. An active buzzer has its own oscillator and only beeps at one fixed pitch, so the music and sound effects would not work.
How to tell them apart: with a steady 3.3 V a passive buzzer only clicks, an active one beeps continuously. Active ones usually have a sticker over the hole.
Drive: a piezo passive buzzer can be connected directly to the GPIO. An electromagnetic buzzer (a few ohms of coil resistance) draws more than the 20 mA a pin should supply and needs a transistor:
GPIO5 -> 1 kOhm -> base of a 2N2222 (NPN) | emitter -> GND | buzzer between 3V3 and the collector (+ to 3V3) | 1N4148 diode in parallel with the buzzer, band (cathode) towards 3V3.
The diode absorbs the voltage spike of the coil when the transistor switches off. Check the E-B-C pin order of your transistor in its datasheet (it varies between models). Drawn in docs/orbit-os-esp32c3-keypad-npn.svg.

Software:
The firmware is a native ESP-IDF project (tested with ESP-IDF v6.1, target esp32c3).
No external libraries are needed: the SSD1306/SH1106 driver and the graphics routines live in components/oled.
The original Arduino sketch is kept in arduino_original/.

Options in main/orbit.h:
OLED_CHIP - OLED_SSD1306 (default) or OLED_SH1106 for 1.3" modules that use that chip.
USE_KEYPAD - 0 = five buttons, 1 = 4x4 keypad (branch feature/keypad).

Project structure:
main/orbit_os.cpp - game engine dispatch, input handling, setup and main loop
main/orbit.h, main/games.h - declarations shared between files
main/core.cpp - display object, sound, buttons, starfield and high scores
main/ui.cpp - common screens: boot, menus, high scores, settings, pause
main/games/ - one file per game: snake, tetris, invaders, breakout, maze, flappy, dino, pong (plus countdown, shared by Breakout and Pong)
main/arduino_shim.h - small replacement for the Arduino functions used (millis, tone, random, GPIO, Preferences/NVS...)
components/oled - SSD1306/SH1106 I2C driver, 5x7 font and drawing functions
docs - assembly diagrams
sdkconfig.defaults - target and console settings

Build and flash with the ESP-IDF terminal:
idf.py set-target esp32c3
idf.py build
idf.py -p COMx flash monitor
If the board does not appear as a COM port, hold BOOT, press RST and release BOOT to enter download mode.

Build and flash with VS Code (Espressif IDF extension):
1. Open this folder in VS Code.
2. Select the ESP-IDF install and set the target to esp32c3 (ESP-IDF: Set Espressif Device Target).
3. Select your COM port and flash method (UART or the built-in USB JTAG).
4. Run "ESP-IDF: Build, Flash and Monitor".

Notes:
GPIO20/21 can be used as controls, so the console runs over the built-in USB Serial/JTAG (see sdkconfig.defaults).
High scores and the sound setting are stored in NVS (namespace "orbit").
GPIO2, GPIO8 and GPIO9 are strapping pins: do not force them low while powering on or resetting (do not hold CENTER on GPIO2 at boot).
ESP32-C3 GPIOs are 3.3 V only and do not tolerate 5 V.

Project:
ORBIT OS is a DIY maker project. The hardware and software can be modified and improved.

Have fun building!
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/0f3b440a-5b1e-40f9-ad3c-e36b484dca99" />
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/851bc020-34df-4464-9c67-971c83947cf8" />
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/cc81bca1-26bd-4383-acd8-a27ac81f34cc" />
<img width="1152" height="2048" alt="image" src="https://github.com/user-attachments/assets/fa08bbfc-646f-4be7-86b3-c9e663a31472" />
<img width="750" height="1334" alt="image" src="https://github.com/user-attachments/assets/d99fb0b2-e893-4556-ab60-abf19dba3e43" />
<img width="750" height="1334" alt="image" src="https://github.com/user-attachments/assets/653ceb9d-74db-4feb-b361-65bb4621d073" />
