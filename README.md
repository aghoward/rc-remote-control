RC Remote Control
-----------------

This repo contains the code for an arduino nano based RC remote controller. An example robot that uses this code can be
found in aghoward/robot-mower.


Hardware
--------

The remote controller uses an arduino nano with an HC05 Bluetooth module. There are two joysticks each with an attached
button. This gives 4 axis of analog input plus two buttons. Each button uses its own hardware debounce circuit so that
we don't need to waste any processing power on that. The HC05 is a power hog, so it should be powered off the battery
directly rather than through the nano.

Software
--------

The software uses the standard arduino library. It transmits the read data across bluetooth with a header and a checksum
to the receiver. The header helps the receiver find the beginning of each packet, and the rudimentary checksum helps the
receiver verify its integrity. Note that since this is an ATMEGA328p device, each integer is transmitted little-endian
byte-order. On boot the controller enters a configuration stage where the user is expected to roll each joystick through
its maximum values then click the stick. This helps find the true maximum values of the sticks and makes the read values
later much more reliable.


Building
--------

`NANO=true make && NANO=true make up` to build and upload the code to the nano.
