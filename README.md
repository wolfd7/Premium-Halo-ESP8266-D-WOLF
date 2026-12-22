# Premium Halo — ESP8266 port | D WOLF LABS

ESP8266 NodeMCU port of the original Premium Halo firmware. The original animation engine, web interface, image assets, coverage control, schedule, breathing mode, and temperature protection are retained.

## Hardware / pin map

| Function | NodeMCU pin | ESP8266 GPIO |
|---|---:|---:|
| Long LED data | D5 | GPIO14 |
| Short LED data | D6 | GPIO12 |
| Relay NPN driver | D1 | GPIO5 |
| Status LED | D2 | GPIO4 |
| 100K NTC divider | A0 | ADC |

The relay output is active HIGH. Use the NPN transistor as a low-side relay-coil driver; the ESP8266 output drives its base through a resistor. Keep the relay coil supply and LED supply switching separate from the ESP8266 supply.

## Power configuration

- LED supply: regulated 5V / 10A.
- FastLED software current limiter: 8500mA.
- ESP8266 and control electronics remain powered continuously; the relay switches the halo LED supply.
- The software current limiter is an estimate, not a substitute for a correctly rated power supply and wiring.

## Thermistor

Configured for a 100K NTC at 25°C with Beta 3950 and a 100K fixed divider resistor. Protection behavior: dim above 55°C, switch off at 65°C, and allow recovery below 50°C. Confirm the thermistor's Beta value and the actual NodeMCU A0 divider range before relying on temperature readings.

## Build

GitHub Actions compiles for `esp8266:esp8266:nodemcuv2` and publishes the `.bin` as an artifact named `Premium-Halo-ESP8266-firmware`.

To build locally with Arduino CLI:

```sh
arduino-cli core install esp8266:esp8266@3.1.2
arduino-cli lib install "FastLED@3.9.4"
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 BuddhaHalo_Premium
```
