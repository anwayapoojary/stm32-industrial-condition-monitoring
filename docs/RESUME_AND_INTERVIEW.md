# Resume and interview preparation

## Resume entry — use after reviewing and reproducing the project

**STM32 Industrial Condition Monitoring System | Wokwi Simulation**

- Implemented an AI-assisted STM32 C++ simulation prototype integrating 12-bit ADC, I2C OLED, UART CSV telemetry and GPIO-based alarm indication with threshold hysteresis.
- Added software SPI loopback fault diagnostics and validated normal, alert and recovery scenarios in Wokwi; reviewed 16 mock-based firmware checks covering boundary conditions and fault handling.

Tools: STM32 Nucleo-C031C6, Arduino STM32, Embedded C++, GPIO, ADC, UART, I2C, software SPI, Wokwi, C++ unit testing.

Only list technologies you understand and can explain. These bullets describe the project, not professional experience. Do not claim that you independently wrote all the code, designed a PCB, used an industrial sensor, programmed a physical board or implemented hardware SPI. Add the real GitHub link after you publish it.

## 45-second explanation

This is an educational STM32 condition-monitoring prototype simulated in Wokwi. A potentiometer models a changing analog process signal. The controller converts the 12-bit ADC value to millivolts, displays it over I2C and sets an LED when the threshold is exceeded. Two thresholds create hysteresis. A software SPI loopback transmits two patterns, and a switch lets me inject a communication fault. The firmware reports normal, alert or fault through timestamped UART CSV telemetry. I can demonstrate the five simulation scenarios and review the automated firmware tests. The implementation was AI-assisted and is a simulation, not physical industrial hardware.

## Interview questions

1. **Why STM32?** It supports common embedded peripherals and this Nucleo board offers a small Cortex-M0+ target to practice resource-aware firmware.
2. **What does ADC resolution mean?** 12 bits gives 4096 codes (0–4095). Nominal mV = round(code × 3300 / 4095).
3. **What is hysteresis?** The alarm turns on at 2200 and clears at 1900. Between the thresholds it retains its prior state, preventing chatter near a single threshold.
4. **What is UART?** Asynchronous serial communication; here the monitor receives 115200-baud CSV rows for debugging and logging.
5. **What is I2C?** An addressed two-wire synchronous bus (SDA and SCL). The OLED uses 0x3C at 100 kHz.
6. **What is SPI mode 0?** Clock idle low; data sampled on rising edges. MOSI sends data, MISO returns it, SCK provides clock, CS selects a slave.
7. **Hardware SPI or software SPI?** Software SPI: GPIO and delays generate the sequence. The loopback tests the data path, not an external SPI device.
8. **Why 0xA5 and 0x5A?** Complementary bit patterns exercise both high and low values in each bit position; grounded MISO cannot return these.
9. **How do you inject a fault?** Toggle the switch to ground MISO. Returned data no longer matches expected bytes; FAULT overrides ALERT or NORMAL.
10. **Why custom OLED code?** The original full graphics library exceeded flash capacity. The compact driver renders one 128-byte page at a time and uses only needed glyphs.
11. **How is sampling non-blocking?** Compare unsigned millis elapsed to 500 instead of using delay(500). I2C writes and short SPI timing delays still block during transfer.
12. **How are logs stored?** The MCU streams CSV over UART; capture it on the laptop. There is no SD card or flash log storage.
13. **What tests were actually run?** Five live simulation scenarios and 16 deterministic host checks. Hysteresis and I2C failure were host-tested; physical validation is not done.
14. **How would you improve for a real product?** Select/calibrate a real sensor, use protected inputs, hardware SPI, watchdog, bus recovery, persistent logging and validate on actual hardware.

## Learn before applying

- [ ] Open the circuit and repeat the five scenarios yourself.
- [ ] Explain each protocol and pin without reading the README.
- [ ] Change both ADC thresholds, predict the result and retest.
- [ ] Run the tests; intentionally change a threshold and observe the test failure, then restore it.
- [ ] Publish a repository with your own demo recording and describe what you personally learned/changed.
