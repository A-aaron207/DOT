# DOT

![DOT Enclosure Preview](images/preview1.png)

A button-free circular wearable HUD pendant (`Ø47.0 × 18.0 mm`) built around the Waveshare ESP32-S3-Touch-LCD-1.28 for Hack Club Fabricate. Instead of physical buttons, DOT uses capacitive touch, lift-to-wake motion sensing, and coin-motor haptic feedback driven by an external AO3400 MOSFET circuit.

## Hardware & BOM

Luckily I got all the required parts from the same web store — Sharvi Electronics — including ₹85.00 flat-rate shipping and 18% IGST (₹553.38). I also switched from the KP 702530 6 mm cell to a slimmer 4 mm KP 402530 500 mAh LiPo cell so the coin motor and the Waveshare stack fit cleanly in the cavity.

* **Full BOM:** [`bom.csv`](./bom.csv)
* **Total Cost:** ₹3,627.72 (~$42.68 USD) — Hack Club Fabricate Tier 4 (under $50)

| Component / Bus | Pins | ESP32-S3 GPIO | Notes |
| :--- | :--- | :---: | :--- |
| **GC9A01 LCD (SPI)** | SCLK / MOSI / CS / DC / RST / BL | `10` / `11` / `9` / `8` / `14` / `2` | 1.28" 240×240 round display |
| **CST816S Touch (I2C)** | SDA / SCL / INT / RST | `6` / `7` / `5` / `13` | Address `0x15` |
| **QMI8658 IMU (I2C)** | SDA / SCL | `6` / `7` | Shared I2C bus, address `0x6B` |
| **1034 Haptic Motor** | PWM Gate | `15` | AO3400 MOSFET + 220 Ω + 10 kΩ + 1N4148 |
| **Battery Monitor** | VBAT_ADC | `1` | 1:2 voltage divider for 3.7V LiPo |

## Enclosure (CAD)

![DOT Enclosure Angle](images/preview2.png)

Two-piece snap-fit circular PETG enclosure (`Ø47.0 × 18.0 mm`) manually modeled in FreeCAD using constrained sketches, fillets, and chamfers for support-free 3D printing. The front shell and backplate include a 1.5 mm outer fillet, an 11.0 × 5.2 mm USB-C cutout, 0.25 mm radial press-fit lip clearance, an integrated motor-locating ring, a fingernail pry notch, and rear HUD engravings.

All CAD files are in [`cad/`](./cad):
* `DOT_enclosure.FCStd` — Native FreeCAD parametric source file
* `DOT_assembly.step` — Full assembly STEP export
* `DOT_front_shell.stl` & `DOT_backplate.stl` — Print-ready STL meshes

## Firmware

I made a starter program in [`firmware/dot_starter/dot_starter.ino`](./firmware/dot_starter/dot_starter.ino) which consists of a starter sketch covering GC9A01 HUD rings, CST816S tap-to-cycle mode, and QMI8658 lift mode. Battery percentage readout is initiated on GPIO 1, along with 15-second auto-sleep and PWM haptic pulses on GPIO 15. I currently have no idea if this script runs with no errors on the ESP32-S3 board as I haven't tested it yet.

## Repository Structure

```text
DOT/
  cad/
    DOT_assembly.step
    DOT_backplate.stl
    DOT_enclosure.FCStd
    DOT_front_shell.stl
  firmware/
    dot_starter/
      dot_starter.ino
  images/
    preview1.png
    preview2.png
    preview3.png
    preview4.png
bom.csv
README.md
