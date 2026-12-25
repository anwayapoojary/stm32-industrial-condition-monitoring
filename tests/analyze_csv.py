#!/usr/bin/env python3
"""Summarize captured UART telemetry using Python's standard library."""
import csv, sys
from collections import Counter
from pathlib import Path
path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parents[1] / 'evidence/wokwi_serial_capture.csv'
with path.open(newline='') as f:
    rows = list(csv.DictReader(f))
if not rows:
    raise SystemExit("No samples")
counts = Counter(row['state'] for row in rows)
times = [int(row['ms']) for row in rows]
for r in rows:
    adc = int(r['adc'])
    mv = int(r['millivolts'])
    assert 0 <= adc <= 4095 and mv == (adc*3300+2047)//4095
    assert r['spi_ok'] in ('0','1') and r['oled_ok'] in ('0','1')
    assert r['state'] in ('NORMAL','ALERT','FAULT')
    assert (r['state']=='FAULT') == ('0' in (r['spi_ok'],r['oled_ok']))
periods = [(b-a) % 2**32 for a,b in zip(times,times[1:])]
print(f'Samples: {len(rows)}')
for state in ('NORMAL','ALERT','FAULT'):
    print(f'{state}: {counts[state]}')
if periods:
    print(f'Observed sample interval range: {min(periods)}–{max(periods)} ms')
print('CSV value and fault flag checks passed')
