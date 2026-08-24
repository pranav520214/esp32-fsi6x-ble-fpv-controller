# ESP32 FS-i6X BLE FPV Controller

An experimental embedded-systems project for connecting FlySky FS-i6/FS-i6X controller input to an ESP32-based Bluetooth Low Energy interface for FPV and simulator-oriented control experiments.

> **Status:** prototype documentation. Confirm the exact firmware path, pin mapping, supported receiver protocol, and tested target applications before hardware use.

## Project goals

- Read RC controller channels through an ESP32-compatible interface
- Translate channel input into a BLE control format
- Support simulator and FPV-control experimentation
- Provide observable calibration and failsafe behaviour
- Document reproducible wiring, pairing, and validation

## Hardware context

The design is intended around:

- ESP32 development board
- FlySky FS-i6 or FS-i6X transmitter
- Compatible FlySky receiver or trainer/data interface
- USB connection for programming and serial diagnostics

Electrical levels and wiring must be checked against the exact board and receiver revision. Do not connect unknown signal or power pins until their voltage and direction are verified.

## Validation checklist

- [ ] Document every pin and voltage level
- [ ] Verify minimum, centre, and maximum values for each channel
- [ ] Confirm channel mapping and reversal
- [ ] Define signal-loss and BLE-disconnect behaviour
- [ ] Test using a simulator or restrained bench setup first
- [ ] Keep propellers removed during firmware and failsafe testing
- [ ] Record latency and reconnect behaviour
- [ ] Add the tested firmware and library versions

## Documentation to add

- `docs/wiring.md` — labelled connections and voltage notes
- `docs/calibration.md` — endpoints, dead zones, and channel mapping
- `docs/failsafe.md` — behaviour during signal or connection loss
- `docs/testing.md` — bench-test procedure and results
- `videos/` — short demonstrations or links to externally hosted media

## Media

Demo media can be placed in the `videos/` directory. Large files should use Git LFS or external hosting to keep clones lightweight.

## Licence

The source repository includes an MIT licence. Third-party libraries, hardware documentation, game/simulator assets, and media remain subject to their own licences.
