ORBIT OS 2.0 – ESP32-C3 Mini Handheld

Full tutorial on my TT: www.tiktok.com/@gpiox46

ORBIT OS is a DIY handheld gaming console based on the ESP32-C3. It features a 128x64 I2C OLED display (SSD1306 or SH1106), five control buttons, a buzzer and eight built-in games.

Features:
ESP32-C3 Mini microcontroller.
128×64 I2C OLED display (SSD1306 by default, SH1106 supported).
8 built-in games.
Five physical control buttons.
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
The display controller is selected with OLED_CHIP in main/orbit_os.cpp (OLED_SSD1306 by default, or OLED_SH1106 for 1.3" modules that use that chip).
Always check the battery manufacturer's charging specifications.
Verify the TP4056 PROG resistor before charging the battery.
Set the step-up converter to 5V before connecting the ESP32.
Never connect 5V directly to an ESP32 GPIO.
Check that the OLED's SDA and SCL pull-ups do not pull the I2C lines to 5V. ESP32-C3 GPIOs are not 5V tolerant.
The battery, charger, converter and ESP32 must have a common electrical ground.
A standard TP4056 module does not necessarily provide proper load sharing. Avoid operating the handheld while charging unless the power circuit supports simultaneous charging and operation.
Use a TP4056 module with suitable battery protection, or provide separate protection against over-discharge.

Pin map (ESP32-C3):
OLED SDA: GPIO8 | OLED SCL: GPIO9 | I2C address 0x3C (the default I2C pins of the ESP32-C3 SuperMini)
UP: GPIO21 | LEFT: GPIO20 | DOWN: GPIO10 | RIGHT: GPIO1 | CENTER: GPIO2
Buzzer: GPIO5
Buttons connect the GPIO to GND (internal pull-ups are used).
Assembly diagram: docs/orbit-os-esp32c3.svg
Keypad prototype (4x4 matrix keypad instead of the buttons): docs/orbit-os-esp32c3-keypad.svg - set USE_KEYPAD to 1 in main/orbit_os.cpp.
Keypad pins: R1-R4 = GPIO6, 7, 10, 20 | C1-C4 = GPIO0, 1, 3, 4. Keys: 2 = UP, 4 = LEFT, 8 = DOWN, 6 = RIGHT, 5 = CENTER.

Software:
The firmware is a native ESP-IDF project (tested with ESP-IDF v6.1, target esp32c3).
No external libraries are needed: the SSD1306/SH1106 driver and the graphics routines live in components/oled.
The original Arduino sketch is kept in arduino_original/.

Project structure:
main/orbit_os.cpp - games, menus and main loop
main/arduino_shim.h - small replacement for the Arduino functions used (millis, tone, random, Preferences/NVS...)
components/oled - SSD1306/SH1106 I2C driver, 5x7 font and drawing functions
sdkconfig.defaults - target and console settings

Build and flash with the ESP-IDF terminal:
idf.py set-target esp32c3
idf.py build
idf.py -p COMx flash monitor

Build and flash with VS Code (Espressif IDF extension):
1. Open this folder in VS Code.
2. Select the ESP-IDF install and set the target to esp32c3 (ESP-IDF: Set Espressif Device Target).
3. Select your COM port and flash method (UART or the built-in USB JTAG).
4. Run "ESP-IDF: Build, Flash and Monitor".

Notes:
GPIO20/21 are used as buttons, so the console runs over the built-in USB Serial/JTAG (see sdkconfig.defaults).
High scores and the sound setting are stored in NVS (namespace "orbit").
GPIO2 is a strapping pin: do not hold the CENTER button while powering on or resetting.

Project:
ORBIT OS is a DIY maker project. The hardware and software can be modified and improved.

Have fun building!
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/0f3b440a-5b1e-40f9-ad3c-e36b484dca99" />
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/851bc020-34df-4464-9c67-971c83947cf8" />
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/cc81bca1-26bd-4383-acd8-a27ac81f34cc" />
<img width="1152" height="2048" alt="image" src="https://github.com/user-attachments/assets/fa08bbfc-646f-4be7-86b3-c9e663a31472" />
<img width="750" height="1334" alt="image" src="https://github.com/user-attachments/assets/d99fb0b2-e893-4556-ab60-abf19dba3e43" />
<img width="750" height="1334" alt="image" src="https://github.com/user-attachments/assets/653ceb9d-74db-4feb-b361-65bb4621d073" />
