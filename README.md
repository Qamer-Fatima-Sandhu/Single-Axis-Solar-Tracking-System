# Single-Axis Solar Tracking System

An Arduino-based Single-Axis Solar Tracking System that automatically rotates a solar panel along a single axis (East–West) toward the strongest light source using digital LDR sensors and an SG90 servo motor, while monitoring solar plate voltage and indicating light detection with an LED.

## Main Idea & Working
1. **Light Sensing:** Two digital LDR sensors (`D5` for Left, `D6` for Right) detect light on either side of the panel. At startup, the SG90 servo motor (`D3`) centers the panel at `90°`.
2. **Single-Axis Tracking:** If light is detected on the left side (`leftLight == LOW && rightLight == HIGH`), the servo increments its angle up to `180°`; if on the right side (`rightLight == LOW && leftLight == HIGH`), it decrements down to `0°`.
3. **Voltage Monitoring & Sunlight Indicator LED:** The Arduino reads the solar panel output on analog pin `A0`, converts it to voltage (`0–5V` scale), and turns on the indicator LED on pin `D9` (with a `220Ω` resistor) whenever the measured voltage is `>= 1.5 V`.
4. **Serial Monitoring:** Every loop prints the current servo angle and solar voltage to the Serial Monitor at `9600` baud for live testing and evaluation.

## Hardware & Pin Mapping
- **Solar Panel (`SP125*63`):** Voltage sense on `A0`
- **SG90 Servo Motor:** Signal on `D3`
- **Left LDR Sensor (DO):** `D5`
- **Right LDR Sensor (DO):** `D6`
- **Sunlight Indicator LED:** `D9` (with `220Ω` resistor)
- **Frame & Demo Model:** Popsicle stick structure and miniature house

## Code & Demo Video
- **Arduino Sketch:** `Solar-Tracking-System.ino`
- **Demo Video:** `Demo.mp4` 
