# Multi-Angle Optical Turbidity & Particle Sensing
ESP32-based data acquisition for four optical angles (inline, forward/side/back scatter) with median filtering, dark/light ambient subtraction, saturation rejection, serial CSV logging and a measured-standard calibration workflow. It reconstructs the optical sensing internship portfolio project; no original measured internship dataset is fabricated.

## Block diagram

```mermaid
flowchart LR
  A[Enclosed optical fixture] --> B[4 angular detector interfaces]
  B --> C[ESP32 ADC1]
  C --> D[Median dark / light readings]
  D --> E[Ambient correction / validity]
  E --> F[Serial CSV]
  F --> G[Measured-standard calibration]
  G --> H[Conditional concentration estimate]
```

## Pin assignments for the earlier prototype
| Channel | ESP32 Dev Module |
|---|---|
| 0° inline | GPIO32 / ADC1 |
| 30° | GPIO33 / ADC1 |
| 90° | GPIO35 / ADC1 |
| 180° | GPIO34 / ADC1 |
| Optical driver enable | GPIO25 (logical enable only) |

Use a suitable, characterized low-voltage analog interface; keep ADC input voltages inside the particular board's permitted range. GPIO34/35 are inputs only. ADC counts are not calibrated voltages. Near-zero dark readings are allowed, but high-rail dark and near-rail illuminated readings are rejected; actual clipping and bias must be characterized. Detector polarity must be measured and configured to match the actual analog interface.
 
**Safety:** Use an enclosed low-power LED bench source by default. If using an existing laser module, use only a properly rated, enclosed, interlocked, qualified optical setup; do not stare into the beam, operate an open laser path, bypass safety features, or directly drive a laser diode from a microcontroller pin. The firmware's enable signal is not a safety interlock. Do not run the acquisition unattended.

## Firmware
```sh
pio run
pio run --target upload
pio device monitor
```
PlatformIO ESP32 Dev Module / Arduino framework (platform pinned to 6.10.0). Configure the actual board and analog interface before flashing. The source starts disabled and accepts a RUN command on serial (115200 baud) for an enclosed bench/LED fixture, STOP to disable. The session automatically stops after one minute. Each cycle records median dark and illuminated raw ADC counts; the optical source turns off after acquisition. The serial CSV fields include signed, polarity-corrected light-minus-dark counts and a validity flag. No fixed conversion to NTU or concentration is assumed.

## Calibration with real measured standards
1. Capture dark/light measurements at known, independently prepared concentration levels and save the CSV (remove prompt lines or keep them as comments). Add a measured `concentration` column per row.
2. Include at least three blank (zero concentration) rows and repeated readings at three or more nonzero standards. Use measured values, known units and controlled geometry; do not label unmeasured mixtures as standards.
3. Install Python packages:
```sh
pip install -r requirements.txt
python calibration/calibrate.py fit standards.csv --unit "clay mass concentration g/L"
python calibration/calibrate.py predict new_measurements.csv
```
The calibration fits optical attenuation plus normalized angle-dependent scattering features using ridge regression, reports leave-one-concentration-level-out MAE, and refuses invalid/out-of-calibration estimates. It is not a certified turbidity meter, and the values are not NTU unless calibrated against appropriate certified turbidity standards.

## Reproducible software tests
```sh
make test
python -m pytest -q calibration
python calibration/demo.py
```
The host tests also compile the complete acquisition loop against a mock Arduino API, checking idle, RUN/STOP, CSV output, invalid command handling and timeout; this is not a target firmware compilation. The demo generates clearly labeled SYNTHETIC data solely to check software behavior. It is not a replacement for measured bench data, and the demo error is not measured sensor accuracy. Actual optical calibration, ESP32 ADC response and circuit performance require the original hardware.

## Interview discussion
Explain scattering versus transmission, geometry, dark subtraction, detector polarity, ADC saturation, calibration against known standards, concentration-level holdout, and practical limitations (ambient light, saturation, geometry, settling and particle size).

See [RESULTS.md](RESULTS.md) for the recorded verification checks.
