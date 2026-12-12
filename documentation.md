# Documentation

## Components
Arduino Uno, HC-SR04 ultrasonic sensor, 16x2 LCD with I2C interface.

## Wiring
| Part pin | Arduino pin |
|---|---|
| Sensor VCC / GND | 5V / GND |
| Sensor TRIG | 9 |
| Sensor ECHO | 10 |
| LCD VCC / GND | 5V / GND |
| LCD SDA / SCL | A4 / A5 |

## Working
The Arduino sends a 10 microsecond trigger pulse. The sensor's echo pulse lasts as long
as the sound takes to travel to the object and back.
Distance (cm) = echo time (us) x 0.0343 / 2. Readings update every 500 ms.

## Limitations
Speed of sound is taken as fixed (about 20 degrees C).
