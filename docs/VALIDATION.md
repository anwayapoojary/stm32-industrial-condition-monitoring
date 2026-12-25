# Validation report

## Live Wokwi simulation (observed)

The compact sketch compiled for the Nucleo C031C6 and ran in the simulator. The initial graphics-library implementation had exceeded flash capacity; it was replaced by a compact OLED driver. No exact flash utilization was recorded.

| ID | Stimulus | Expected | Observed representative serial row | Result |
|---|---|---|---|---|
| W1 | Input minimum, loopback intact | NORMAL | 2271,0,0,1,1,NORMAL | Pass |
| W2 | Input maximum, loopback intact | ALERT | 3271,4095,3300,1,1,ALERT | Pass |
| W3 | Switch routes MISO to ground | FAULT | 4271,4095,3300,0,1,FAULT | Pass |
| W4 | Restore loopback, input maximum | ALERT | 5771,4095,3300,1,1,ALERT | Pass |
| W5 | Input returns to minimum | NORMAL | 7271,0,0,1,1,NORMAL | Pass |

OLED NORMAL, ALERT and FAULT were visually observed. The telemetry capture contains 11 consecutive observed rows at 500 ms simulated-time intervals. This is not a measured physical response-time claim or a long-duration reliability test.

## Host tests (executed)

The actual sketch is included in a C++17 harness with lightweight Arduino/Wire mocks. Sixteen assertions passed, covering CSV header and sample schedule, both ADC endpoints, hysteresis in both directions, exact threshold boundaries, SPI failure and recovery from both normal and alarm states, mock I2C NACK/ACK recovery and unsigned time rollover. Each normal sample check also checks the onboard LED state, 16 generated SCK rising edges, idle-low SCK, idle-high CS, and the full CSV line.

Mock tests do not prove electrical behavior, hardware SPI compliance, timing, OLED pixel correctness or bus recovery. I2C fault injection and hysteresis boundary cases were tested on the host, not verified interactively in Wokwi. No real board has been tested.
