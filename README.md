# Practical 10 – Soil Moisture Based Water Pump Control

## Circuit 1: Soil Moisture Monitoring and Automatic Pump Control

### Aim
To read the soil moisture sensor value using an Arduino Uno and use a threshold value to control indicator LEDs and a relay-operated motor/pump.

### Components visible in the screenshot
- Arduino Uno
- Soil moisture sensor
- Relay
- DC motor/pump
- External power supply
- Red and green LEDs
- Current-limiting resistors
- Breadboard and jumper wires

### Pin connections
Based on the supplied sketch:
- Soil moisture sensor analogue output → Arduino A0
- Indicator outputs → Arduino digital pins 11 and 12
- Relay control output → Arduino digital pin 2
- Arduino 5V and GND → sensor/control circuit supply and common ground as shown

The screenshot shows the soil sensor, relay, motor/pump and two LED indicators. The exact LED colour-to-pin assignment and relay terminal connections should be checked against the Tinkercad pin labels before rebuilding the circuit.

### Working
1. The Arduino reads the soil moisture sensor through analogue pin A0.
2. The reading is printed in the Serial Monitor at 9600 baud.
3. If the reading is below 400:
   - Digital pin 11 is set HIGH.
   - Digital pin 12 is set LOW.
   - Digital pin 2 is set HIGH (relay control).
4. If the reading is 400 or higher:
   - Digital pin 11 is set LOW.
   - Digital pin 12 is set HIGH.
   - Digital pin 2 is set LOW.
5. The Arduino waits 10 milliseconds and repeats the reading.

### Important notes
- The code uses a fixed threshold of `400`; the meaning of higher/lower readings depends on the sensor module and its calibration.
- The code treats a reading below 400 as the condition that activates pin 2 and deactivates pin 12.
- Relay modules can be active-HIGH or active-LOW. Confirm the relay module's behaviour in Tinkercad before relying on the pump switching behaviour.
- The supplied code is preserved exactly; no code changes have been made.

### Files
- `circuit-1.webp` – Tinkercad circuit screenshot
- `circuit-1.ino` – Original Arduino sketch
