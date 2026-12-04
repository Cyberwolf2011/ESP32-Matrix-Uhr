
ESP32 Matrix Clock

This digital clock uses an ESP32 and a red 32×8 LED matrix. At startup, the ESP32 connects to Wi-Fi, gets the current time from an NTP server, and displays it as HH:MM in 24-hour format. Once you upload the sketch, you can power the clock from a USB power adapter.

Features

- Synchronizes when it connects to Wi-Fi and once an hour afterward.
- Adjusts automatically for daylight saving time in the Europe/Berlin time zone.
- Keeps time using its last synchronization if Wi-Fi drops temporarily. The ESP32 tries to reconnect automatically.
- Displays --:-- after startup until it has the time.

Parts and Wiring

- An original ESP32 board. The project was tested with an ESP32-D0WDQ6.
- One 32×8 FC-16 module with four MAX7219 drivers.
- A USB cable and a 5 V power supply.
- Jumper wires and a level shifter such as the 74AHCT125 for the three signal lines.

Connect the wires to the matrix's IN connector.

- VCC — 5 V
- GND — Common ground for the power supply and the ESP32
- DIN — GPIO23 through the level shifter
- CLK — GPIO18 through the level shifter
- CS / LOAD — GPIO5 through the level shifter

The ESP32 GPIOs use 3.3 V logic. With a 5 V supply, the MAX7219 specifies a minimum input-high voltage of 3.5 V. A 74AHCT125 powered at 5 V shifts the three signals from 3.3 V to 5 V. MAX7219 datasheet (https://www.analog.com/media/en/technical-documentation/data-sheets/MAX7219-MAX7221.pdf) · 74AHCT125 datasheet (https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf)

Installation

1. In the Arduino IDE, install the esp32 board package from Espressif Systems using Boards Manager. Arduino-ESP32 installation guide (https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
2. Install MD_MAX72XX using Library Manager. MD_MAX72XX (https://github.com/MajicDesigns/MD_MAX72XX)
3. Copy MatrixUhr/WlanDaten.example.h to MatrixUhr/WlanDaten.h. Enter your Wi-Fi name in WifiSsid and your password in WifiPassword, keeping the quotation marks. The original ESP32 needs a 2.4 GHz Wi-Fi network.
4. Open MatrixUhr/MatrixUhr.ino and connect the ESP32 with a USB data cable. Choose ESP32 Dev Module and the serial port. On Linux, the port might be /dev/ttyUSB0.
5. Upload the sketch from the Arduino IDE. Open the Serial Monitor at 115200 baud to check the Wi-Fi connection and see the first synchronized time.

The sketch was compiled with Arduino-ESP32 3.3.13 and MD_MAX72XX 3.5.1. To synchronize, the ESP32 needs to reach either pool.ntp.org or time.cloudflare.com over Wi-Fi.

Changing the Settings

- Change the Wi-Fi network — Edit MatrixUhr/WlanDaten.h and upload the sketch again.
- Adjust the brightness — Set Brightness in MatrixUhr/MatrixUhr.ino to a value from 0 to 15.
- Change the time zone — Set TimeZone in MatrixUhr/MatrixUhr.ino to the appropriate POSIX time zone rule.

The repository includes the empty WlanDaten.example.h template. Keep your personal WlanDaten.h on your computer. Git ignores that file. When uploading through the browser, check the selected files yourself.

Troubleshooting

- The display stays at --:--. Check whether the Wi-Fi network and an NTP server are reachable. The Serial Monitor shows whether the ESP32 connects to Wi-Fi.
- The display does not respond. Check the IN connector, the common ground, and all three signal wires. The sketch uses GPIO5 for CS.
- The ESP32 does not appear as a port in the Arduino IDE. Check the USB data cable and look for the board under Tools → Port.

License and Credits

The sketch and documentation in this repository are available under the MIT License. The separately installed Arduino-ESP32 and MD_MAX72XX dependencies are available under their respective licenses.

OpenAI Codex helped write the sketch, troubleshoot the display, and prepare the documentation. The build and clock were tested on physical hardware.

----------------------------------------------------------------

MIT License

Copyright (c) 2026 ESP32-MatrixUhr contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.


GitHub upload guide
https://docs.github.com/en/repositories/working-with-files/managing-files/adding-a-file-to-a-repository
