# Recorded software verification

- Portable C++ tests: median filtering, ambient subtraction, channel polarity, ADC saturation checks — **PASS**.
- Mocked full Arduino acquisition loop: idle, RUN/STOP, CSV output, invalid command handling and automatic session timeout — **PASS**.
- Python calibration tests: 3 passed (synthetic model, rejection of out-of-domain/invalid input, blank requirements).
- Clearly labeled synthetic demonstration: leave-one-concentration-level-out MAE 0.0122 synthetic concentration units.

This error is generated on synthetic data solely for calibration-code testing. No field-measurement accuracy, actual water particle percentage, or NTU performance is claimed. ESP32 firmware requires target-toolchain and hardware verification.

PlatformIO target build was attempted with espressif32 6.10.0. The Xtensa toolchain installed, but the Arduino framework dependency download encountered a mirror access error and did not complete during this verification. No ESP32 firmware binary or physical target test is claimed. Use `pio run` once the framework dependency is available.
