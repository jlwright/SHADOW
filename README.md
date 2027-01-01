<div align="left">
<pre>
╔═══════════════════════════════════════════════════════════════════════════════════════╗
║          _______. __    __       ___       _______    ______   ____    __    ____     ║
║         /       ||  |  |  |     /   \     |       \  /  __  \  \   \  /  \  /   /     ║
║        |   (----`|  |__|  |    /  ^  \    |  .--.  ||  |  |  |  \   \/    \/   /      ║
║         \   \    |   __   |   /  /_\  \   |  |  |  ||  |  |  |   \            /       ║
║     .----)   |   |  |  |  |  /  _____  \  |  '--'  ||  `--'  |    \    /\    /        ║
║     |_______/    |__|  |__| /__/     \__\ |_______/  \______/      \__/  \__/         ║
║                                                                                       ║
║                      Small Handheld Arduino Droid Operating Wand                      ║
╚═══════════════════════════════════════════════════════════════════════════════════════╝
</pre>
</div>

**Last revised:** 4/15/19

**Written by:** KnightShade

Inspired by the PADAWAN by danf, with bug fixes from BlackSnake and vint43,
PWM motor controller contributions by JoyMonkey/Paul Murphy, and credit to
Brad/BHD.

## License

This program is free software: you can redistribute it and/or modify it.
This program is distributed in the hope that it will be useful, but without
any warranty, including the implied warranty of merchantability or fitness for
a particular purpose.

## Requirements and supported controllers

You will need an Arduino Mega 1280/2560 to run this sketch, as a normal Arduino
(Uno, Duemilanove, etc.) does not have enough SRAM and flash.

This is written to be a universal sketch, supporting multiple controller
options:

- Single PS3 Move Navigation controller
- Pair of PS3 Move Navigation controllers
- Android phone (limited controls)

Future planned enhancements:

- Xbox 360 controller (these also use the USB Host Shield)
- PS3 DualShock controller
- PS4 DualShock controller

The PS3 Bluetooth library was developed by Kristian Lauszus
([kristianl@tkjelectronics.com](mailto:kristianl@tkjelectronics.com)).
For more information, visit the [project blog](http://blog.tkjelectronics.dk/).

## Holoprojector support

- **Legacy support:** Based on Padawan, using a second Arduino (Teeces). This
  used a Padawan Dome sketch loaded to the Teeces Logics and leveraged Bill
  Porter's EasyTransfer libraries. Legacy support will likely be deprecated
  and removed in time.
- **Long-term support:** SHADOW control will be isolated from particular logic
  hardware, with a planned migration to I2C dome commands with PWM support.
  Holoprojector servos and LEDs will be driven by
  [Adafruit product 815](http://www.adafruit.com/product/815), which can drive
  six servos and three LEDs. PWM allows LED brightness "flicker."

## Cytron SmartDriveDuo-30 (foot drive)

- **PWM_PWM mode:** Set the Cytron DIP switches to `10110100`.
- **Serial Simplified mode:** Set the DIP switches to `11011100` (115200 baud).
  - Input mode (`SW1`–`SW3`): `110` — Serial Simplified.
  - UART baud rate (`SW4`–`SW6`):

    | Switches | Baud rate |
    | --- | ---: |
    | `000` | 1200 |
    | `001` | 2400 |
    | `010` | 4800 |
    | `011` | 9600 |
    | `100` | 19200 |
    | `101` | 38400 |
    | `110` | 57600 |
    | `111` | 115200 |

## SyRen 10 dome drive

- For packetized serial, set switches 1, 2, and 4 down; set all others up.
- Support for SyRen Simple Serial was removed due to problems. Contact
  DimensionEngineering to request an RMA to flash the firmware.
- Some place a 10K ohm resistor between S1 and GND on the SyRen 10 itself.

## Sound hardware

- 200 W Bluetooth 5.0 amplifier board TPA3116D2, 100 W + 100 W stereo dual
  channel amplifier
- DIYables MP3 Player Module for Arduino, ESP32, ESP8266, and Raspberry Pi

## Serial communication (Mega ADK)

| Port | Mega pins | Purpose |
| --- | --- | --- |
| Serial0 | 0 (RX), 1 (TX) | Debugging |
| Serial1 | 19 (RX), 18 (TX) | Sound |
| Serial2 | 17 (RX), 16 (TX) | SyRen |
| Serial3 | 15 (RX), 14 (TX) | Dome communication |

<br>
<br>
<br>

Introducing S.H.A.D.O.W. (Small Handheld Arduino Droid Operating Wand)
A droid control system based on DanF's Padawan that uses a PS3 Move Navigation Controller

As I've been working with my R2, I've found that it is advantages to have a small controller that is easily concealed.

My droid initially used a PS2 controller connected to a C6C - so the controller isn't too large... and in cooler weather, I could easily conceal it within a Jacket pocket. 
During the summer however, I learned that it was much easier for those intently looking to spot the droid handler. This led me down a path toward looking at alternate controllers.

I had also wanted to have some more automation for the dome than the C6C offers.
This had me looking at PADAWAN - as aside from the C6C it used many of the same electronics that I already had in R2 - I just needed to add an Arduino into the mix.

As I started down that path - I started to look at different controller options - wondering what could interact with an Arduino.
I had heard that some were using Wii Nunchucks to control their droid - and that sounded interesting. 
As I researched wireless Wii Nunchucks - the range of the typical wireless nunchuck seemed to be limited to about 3 meters, which was too short for a droid.

In my musings, I wandered across the PS3 Move Navigation Controller:

Being essentially the left half of a PS3 controller - it was considerably smaller than what I was using. 
Its wireless was bluetooth (Class 2) which has a range of about 33 feet. 
I found a USB Host Shield from Circuits@home.com
Which had a set of drivers that would interface with wireless PS3 controllers (both the DualShock as well as the Move Navigation)

It seemed like all of the key elements existed to travel down this path - and I've been able to do so succesfully.
My droid has been successfully running this way for over 6 months now.

This project is to bring other people in on the fun, and to continue to improve the codebase.

Additional information can be found in this thread on Asromech.net:
http://astromech.net/forums/showthread.php?19298-S-H-A-D-O-W-Padawan-based-mini-PS3-Controller

-Darren Blum - aka KnightShade