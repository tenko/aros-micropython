# aros-micropython

[Micropython](https://github.com/micropython/micropython) port to AROS with support for Rasberry Pi hardware peripherals (GPIO, UART, I2C, SPI, PWM).
This is based on the standalone port to Rasberry Pi here : [micropython-raspberrypi](https://github.com/boochow/micropython-raspberrypi/)

Warning : This is a work in progress and only partly tested (GPIO, UART confirmed working).

## How to build
```shell
wget https://github.com/micropython/micropython/archive/refs/tags/v1.29.0.tar.gz
tar -xaf v1.29.0.tar.gz
git clone https://github.com/tenko/aros-micropython.git
patch -p0 < aros-micropython/vfs_posix_file.patch
cd aros-micropython
make
```
The build was performed with help of [aros-compiler-docker](https://github.com/BlitterStudio/aros-compiler-docker)

This is tested on Pi400 and Rasberry Pi4 and older version should work.
The Pi5 is not supported as it has a completely different architecture which is currently not well documented.

## How to use

The pinout og the 40 pin connector is found in the official documentation for the [raspberry-pi](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html).

Be careful with the 5V pins as the GPIO pins does are only 3V3 tolerant.

The pins are fragile and can only sink or supply 50mA. Using a LED or similar must therefore use a current
limit resistor. The size of the resistor is dependent on the forward voltage of the particular
LED.

I use the "Adafruit T-Cobbler Plus" which allows the 40 pin connector to be
used with a standard bread board and the pins are clearly marked.

### GPIO Example:

```python
# Example blinking LED on pin 21
# Stop loop with Ctrl+C on the keyboard
import time
from machine import Pin
pin = Pin(21, Pin.OUT)
while True:
  time.sleep_ms(500)
  pin.toggle()
```

### UART Example:

UART has no clock signal, so the parameters needs to be matched.
The RPi UART can only change the baudrate.

Other parameters:
 - Databits : 8
 - Parity : None
 - Stop bits: 1
 - Flow control : None

TX pin is on pin 14 and RX pin is on pin 15.

When connecting to other device the TX/RX pair must be crossed.

```python
# Example uart echo server
# Stop loop with Ctrl+C on the keyboard
import time
from machine import UART

uart = UART(0, baudrate = 9600)

while True:
  if uart.any():
    ch = uart.read(1)
    print(chr(ch[0]), end = "")
    uart.write(ch)
  time.sleep_ms(10)
```
