---
title: "DOT "
github: "https://github.com/A-aaron207/DOT"
description: "DOT is a compact, pendant type wearable Robot that also lives with you as a companion! It's Powered by a Waveshare ESP32-S3 attached to a 1.28\" round touch LCD Display. The Display views animated expressions of a Robot face which gives different reactions and also haptic feedback coming from a 3v coin vibrator when detecting the motion gestures from the onboard accelerometer in the ESP32. I'm also designing a custom snap-fit PETG pendant enclosure to 1:1 mm tolerances, followed by a discrete MOSFET + flyback diode from the haptics driver circuit. Just building to understand CAD packaging, Interactive UI haptics and wearable form factor of tech."
created_at: "2026-12-12"
total_time: "12h 12m"
---

# December 12, 2026: Finalized BOM, schmatic check and firgured Wiring Diagram
<!-- fabricate:entry 6021 -->

December 12, 2026: Decided the BOM and hand drew wiring diagram

Today I locked the BOM by finalizing all the parts for DOT and drew the complete wiring diagram before starting for the enclosure in CAD.


Firstly I thought I could use ESP32-C3 by seeed studio and an OLED 0.96 inch display, For that I would need to figure out how can I put 5 buttons in there.. found that hard so I decided to use a full Touchscreen instead. Then before thinking about accelerometer, charging system or anything else I spotted this Waveshare ESP32-S3-Touch-LCD1.28.


This was literally like Gold for my Project as it comes with ESP32, Accelerometer, Charging system, GPIO, WiFi, BLE, Touchscreen and Even a USB C port all in one board. I removed all other separate parts and decided to go with this single board.


I am thinking to put a 450-500mAH 3.7v LiPo Battery in here that should give enough and reasonable battery life.


Then I needed to figure out the Haptics. I've Decided to Go with the 1034 3V coin vibrator Motor using an external low side AO3400 N-MOSFET switch controlled by the GPIO 15 from ESP32, as the P4/P5 MOSFET pads are unpopulated on the Waveshare Board. GPIO 15 routes through a 220 ohm current-limiting resistor to the MOSFET gate along with a 10k ohm pull down resistor to the GND to keep the motor off at boot. The positive Lead connects to the 3.3v rail and the negative line is switched to GND through drain and source of the MOSFET with a 1N4148 flyback diode placed across the terminals of the Motor.


![](https://fabricate.hackclub-assets.com/98f8e65f99e3f738adf94866e76f26d524f713c667d42c7106e5bebba9ba7ccf/image-png/image.png)



1 part done, a few more to go—next up are the CAD enclosure design and the software stack. (Note: I spent a few hours researching the BOM, checking the Waveshare schematic, and visualizing the wiring before creating the project page on Fabricate, which is included in this entry's time.)

**Total time spent: 3h 30m**

# December 12, 2026 (entry 2): Designed the 3D enlcosure in FreeCAD
<!-- fabricate:entry 6036 -->

December 12, 2026 (another milestone): Designed the Enclosure in FreeCAD for DOT

The very same day I also made the 3D model for the DOT's enclosure. Also managed to give carvings at the back of the model on Sans Serif font.

I modeled two piece circular wearable chassis respect to the round Display form Factor of ESP-32-S3 board. Used 2D sketches, pads, pockets, fillets and chamfers for support-free PETG 3D printing.

I kept the outer wall completely button free for a clean look and the Waveshare ESP32-S3 also had a touchscreen so there is obviously no need of buttons, I can also use lift-to-wake controls by the QMI8658 6-axis IMU.

![](https://fabricate.hackclub-assets.com/2049489e24fb8f00c679f17adf1e5de8d0797d789777f4ed02475e736a405a72/image-png/preview1.png)

Talking about the front shell-
Stepped interior pockets: I padded the Ø47.0 mm main cylinder which is 15.5 mm tall and then a three tier pocketed stack from the rear face. A 
Ø43.0 × 10.2 mm main cavity for the battery and PCB which has 2.0 mm side wall. 

Cutouts for pendant chain: Sketched and padded a rounded bail at 12 o'clock geometry with a Ø5.0 mm cord hole and also pocketed a pill shaped USB-C cutout at 6 o'clock.


![](https://fabricate.hackclub-assets.com/46edf53b2a395e25ad9d68df64e061de3425d88e1c6daee927cfd36407eec0ba/image-png/preview3.png)

About Bezel and perimeter: I applied a 1.5mm outer fillet with a 0.5 mm inner chamfer for screen, twin 0.35 mm perimeter grooves for grip and a four cardinal crosshair notches on the front bezel.

![](https://fabricate.hackclub-assets.com/41803ce178f416a82267ae7d5363d415e7ae9f3e0268f386f14647881ce50134/image-png/preview4.png)

And now for the Backplate-

Press fit lip for the vibration motor: Padded a Ø47.0 × 2.5 mm rear cap along with a Ø42.5 mm OD / Ø39.5 mm ID inner lip which is 2.2mm tall, leaving a 0.25mm clearance for a screwless PETG snap fit.

Rear carvings: I placed a 1.5 mm rear edge fillet with a hidden fingernail pry notch along a seam at the bottom at 0.45 mm with some HUD rings and "DOT" carvings in Sans serif 

![](https://fabricate.hackclub-assets.com/591ae7e89a5daf81e4c1e38e845b406bed3b669c10a5cbad620cd7204cffa620/image-png/image.png)

I've also upload the CAD files in the Repo in a separate cad/ subfolder.

(dayumm this was too much for first day)

**Total time spent: 1h 54m**

# December 13, 2026: BOM and starter firmware got published on repo
<!-- fabricate:entry 6158 -->

December 13, 2026: I finished and finalized the BOM and also made a starter firmware.

Luckily I got all the required parts from the same web store - Sharvi Electronics. I also calculated full prices and shipping costs (varying by location). They're giving a flat rate shipping for 85rs or $1.1 or something depending on my location.

I also switched from the KP 702530 6mm cell to a slimmer 4mm KP 402530 500 mAh LiPo cell so the coin motor and the Waveshare stack fit cleanly in the cavity.

![](https://fabricate.hackclub-assets.com/e3a7dcdd71ac57d9df9c94c2a908115a89a97d124952ecb8c1c570547cb22230/image-png/image.png)

About the firmware, I made a starter program for DOT which consists of a starter sketch covering GC9A01 HUD rings, CST816S tap-to-cycle mode, and QMI8658 lift mode. Battery percentage readout is initiated on GPIO 1, along with 15-second auto-sleep and PWM haptic pulses on GPIO 15. I currently have no idea if this script runs with no errors on the ESP32-S3 board as I clearly haven't tested it yet.

![](https://fabricate.hackclub-assets.com/562ee9148df7704f2f3f530c6bef0f49abb68459b3b896a83ae94f448d8d6a32/image-png/image.png)

And some repo cleanups...
I pushed:
- `images/` -> including the preview screenshots of the 3D model in FreeCAD.
- `bom.csv` (I discussed earlier)
- `firmware/` -> contains `dot_starter/` -> that contains `dot_starter.ino`, the starter code.

**Total time spent: 5h 36m**

# December 14, 2026: Created the initial README.md in repo
<!-- fabricate:entry 6262 -->

December 14, 2026: I finally made and committed the initial README.md file for The Repo

What I included in the Readme:
-CAD preview render screenshots
-ESP32-S3 pin out table (covering GC9A01 display, CST816S touch, QMI8658 IMU, the AO3400 MOSFET and Battery divider at GPIO 1)
-firmware summary
-BOM total (rs 3,627.72, varies on location)

![](https://fabricate.hackclub-assets.com/88735fbbd074122c701ea360e1f1aa73eef6c2b2315cce89a547cb7087336116/image-png/image.png)
![](https://fabricate.hackclub-assets.com/c3f36e65f2e20f038cb4332f1639c1886aa7785e3813864b58cf0f3b1d839531/image-png/image.png)
![](https://fabricate.hackclub-assets.com/d77471b378bf77d114fbed67c655e169f9b4e71c7b447a575bf1d2cfc01c382f/image-png/image.png)




After this Journal, I'm waiting for your review...

**Total time spent: 1h 12m**
