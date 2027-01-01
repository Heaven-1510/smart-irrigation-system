# Smart Irrigation System

An Arduino Uno project that waters a plant when a soil moisture probe reports dry soil. The original college prototype used a resistive probe. This portfolio rebuild uses a capacitive analog probe to avoid passing current through exposed sensing electrodes.

## Project overview

- Arduino Uno reads an analog capacitive soil moisture sensor.
- A single-channel relay module switches a 12 V DC pump.
- The pump receives power from a separate 12 V supply. The Uno never powers the pump.
- The sketch uses calibration readings, a moisture deadband, short watering pulses, soak time, and a maximum pump-on limit.

The initial design assumes a DFRobot SEN0193 or a similar analog capacitive sensor, a relay module that accepts 5 V logic, and a pump compatible with the selected 12 V supply. Confirm the labels and ratings on the actual modules before wiring.

## Parts

See [BOM.md](BOM.md) for the full Bill of Materials table, power/current verification template, and calibration record.

- Arduino Uno
- Analog capacitive soil moisture sensor, such as DFRobot SEN0193
- Single-channel relay module with a 5 V-compatible input
- 12 V DC pump
- 12 V supply sized for the pump's startup and running current
- 12 V to regulated 5 V DC-DC buck converter sized for the Uno, sensor, and relay module
- Tubing, reservoir, and jumper wires
- Optional flyback suppression for the pump if it is not already built in

The old prototype was described as using a 120 W power bank. A 120 W rating alone does not confirm that it can provide 12 V DC. Check its output labels and the pump current before reusing it. The recommended power path is a verified 12 V source for the pump and a buck converter from that 12 V rail to regulated 5 V for the Uno, sensor, and relay module. If the bank only has USB-C PD, use a suitable PD trigger only when the bank explicitly supports 12 V and can supply the pump's startup current. Do not connect 12 V to the Uno's 5 V pin. When powering the Uno through its 5 V pin from the buck converter, disconnect that 5 V feed before plugging in USB to avoid backfeeding.

## Wiring

![Wiring diagram showing the Uno, sensor, relay, pump, 12 V source, and 5 V buck converter](wiring_diagram.svg)

### Sensor to Uno

| Sensor | Arduino Uno |
| --- | --- |
| VCC | 5V (or the sensor's documented supply voltage) |
| GND | GND |
| Analog output | A0 |

Keep the sensor's electronics above the soil and dry. Insert only the probe section to the depth recommended by its maker.

### Relay input to Uno

| Relay module | Arduino Uno |
| --- | --- |
| VCC | regulated 5V buck output, if required by that module |
| GND | GND |
| IN | D7 |

Connect the regulated 5 V buck output to the Uno's 5V pin and the sensor VCC. The Uno, sensor, and relay module share the buck converter's ground. Do not connect USB while the external 5 V feed is connected to the Uno's 5V pin.

This sketch assumes a common active-low relay module. Set `RELAY_ACTIVE_LOW` near the top of the sketch to `false` if the module is active-high. Do not connect a bare relay coil directly to an Uno pin; this project expects a relay module with a driver circuit.

### Pump power through relay contacts

Wire the pump's supply through the relay's COM and normally-open (NO) contacts so the pump is off when the relay is not energized. Follow the contact diagram printed on the relay module. Keep the pump's 12 V path separate from the Uno's 5 V logic path. Use a contact rating suitable for the pump's DC startup current. For a brushed DC pump, add correctly polarized flyback suppression across the pump if the pump or module does not already provide it.

The relay module, sensor, and Uno need a shared logic ground unless the relay module's documented isolation scheme says otherwise. Do not join the pump's positive lead to an Arduino pin.

## Calibration

1. Leave the pump disconnected while bringing up the sensor and sketch.
2. Open Serial Monitor at 115200 baud and record the raw reading with the probe in representative dry soil.
3. Record the raw reading at the moisture level where you want watering to stop. Use soil in the same pot and at the same insertion depth; readings in air or a glass of water do not represent your potting mix.
4. Put those two values in `DRY_RAW` and `WET_RAW`. The sketch supports either reading direction, but the values must differ by at least 80 ADC counts.
5. Set `CALIBRATION_CONFIRMED` to `true` only after recording both readings. The pump stays disabled while it is `false`.
6. Set the start and stop percentages to suit the plant and soil. The defaults start below 35% and stop above 55%.
7. Verify the relay's off state and pump direction with the pump supply disconnected first. Then test with the pump and water safely contained.

Moisture percentage is a calibrated relative value, not a lab measurement of volumetric water content. Recalibrate if the probe, potting mix, or insertion depth changes.

## Safety behavior

- The relay is commanded off as soon as the board starts.
- A sensor reading outside the ADC range or unusable calibration stops the pump.
- Watering starts below the dry threshold and stops above the wetter threshold to reduce relay chatter.
- Water is applied in short pulses with a soak period between them.
- A watering cycle is capped at 20 seconds of total pump-on time, then waits 10 minutes before checking again.

These limits are software safeguards, not a substitute for checking the pump, relay, power supply, tubing, and unattended operation. Start with the pump disconnected and confirm the relay behavior before connecting water or power.

## Files

- `smart_irrigation_system.ino` — Arduino sketch
- `wiring_diagram.svg` — System wiring diagram
- `BOM.md` — Bill of Materials, power verification, and calibration template
- `LICENSE` — MIT License

## Next portfolio updates

- Add photos of the actual build and wiring after the rebuild.
- Record the exact pump, relay, sensor, and power-bank model numbers in `BOM.md`.
- Add a measured calibration table and test notes from the finished hardware.

## License

This project is licensed under the [MIT License](LICENSE).

