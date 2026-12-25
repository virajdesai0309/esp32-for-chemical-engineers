# Safety

## Protect yourself

- **Low voltage only.** Everything here runs from USB (5 V) or the ESP32's 3.3 V pin. Never connect mains voltage to anything in this repo, including the relay module, even if the relay is marked 250 V.
- **Laser module:** never look into the beam or point it at people, animals or shiny surfaces.
- **MQ-2 gas sensor:** it contains a heater and gets warm. Do not release flammable gas to test it.
- If something smells, smokes or gets hot, unplug the USB cable first and investigate afterwards.

## Protect the ESP32

- **3.3 V is the maximum for signal pins.** Espressif gives the GPIO voltage tolerance as [3.6 V](https://docs.espressif.com/projects/esp-faq/en/latest/hardware-related/hardware-design.html). A 5 V signal can damage a pin. Think of it as the design pressure of the line.
- **Two modules in a typical kit can output 5 V when powered from 5 V:** the ultrasonic sensor (ECHO pin) and the MQ-2 gas sensor (AO pin). Use a [voltage divider](01-basics/06-voltage-divider/README.md) to let the pressure down first.
- **Never join 3V3 or 5V directly to GND.** That is a short circuit: full pressure with no restriction.
- **Unplug USB before changing wiring.** Isolate, then work.
- **Never connect an LED without a resistor.**
- Don't power motors or servos from a signal pin or the 3V3 pin.

## Not for real plant use

These projects teach ideas. They are not certified for hazardous areas, not SIL-rated, and not a substitute for proper instruments, alarms or interlocks. In particular, never rely on the gas sensor project to detect a real leak.
