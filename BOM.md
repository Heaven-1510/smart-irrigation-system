# Bill of Materials (BOM)

Component list and specification template for the Smart Irrigation System. Fill in the **Exact Model / Part No.** and **Measured / Verified Ratings** columns once the rebuild hardware is finalized.

## Core Components

| # | Component | Qty | Key Requirements | Exact Model / Part No. | Notes |
| --- | --- | --- | --- | --- | --- |
| 1 | Microcontroller | 1 | Arduino Uno (ATmega328P, 5 V logic, analog input `A0`, digital output `D7`) | *TBD (e.g., Arduino Uno R3)* | Never power the Uno `5V` pin and USB simultaneously |
| 2 | Soil Moisture Sensor | 1 | Analog capacitive probe, 5 V-compatible, corrosion-resistant | *TBD (e.g., DFRobot SEN0193)* | Keep onboard electronics dry above soil |
| 3 | Relay Module | 1 | Single-channel, 5 V logic input with onboard driver, NO/COM contacts rated for 12 V DC pump startup current | *TBD* | Sketch defaults to `RELAY_ACTIVE_LOW = true` |
| 4 | Water Pump | 1 | 12 V DC pump | *TBD* | Record both steady-state and stall/startup current |
| 5 | 12 V Power Source | 1 | Regulated 12 V DC output sized for pump startup + 5 V logic load | *TBD* | If using a USB-C PD power bank, verify 12 V PDO support + PD trigger rating |
| 6 | DC-DC Buck Converter | 1 | 12 V in to regulated 5.0 V out (sized for Uno + sensor + relay coil) | *TBD* | Verify 5.0 V output with a multimeter before connecting the Uno |
| 7 | Flyback Diode *(optional)* | 1 | Reverse-biased diode across brushed DC pump terminals (e.g., 1N4007 or Schottky rated above pump current) | *TBD* | Omit only if the pump or relay module already includes suppression |
| 8 | Plumbing & Wiring | 1 set | Silicone tubing, water reservoir, jumper wires, terminal/power connectors | *TBD* | Keep 12 V pump wiring physically separate from 5 V logic wiring |

## Power & Current Verification (Fill After Testing)

| Rail | Target Voltage | Measured Idle Current | Measured Peak / Startup Current | Notes |
| --- | --- | --- | --- | --- |
| 12 V Pump Rail | 12.0 V | *TBD* | *TBD* | Check voltage sag during pump startup pulse |
| 5 V Logic Rail | 5.0 V | *TBD* | *TBD* | Measured at buck converter output before Uno connection |

## Calibration Record (Fill After Testing)

| Condition | Raw ADC Reading (`A0`) | Notes |
| --- | --- | --- |
| Probe in dry potting mix (`DRY_RAW`) | *TBD (placeholder: 700)* | Same pot and insertion depth as final install |
| Probe at target wet stop point (`WET_RAW`) | *TBD (placeholder: 350)* | Must differ from `DRY_RAW` by at least 80 counts |
