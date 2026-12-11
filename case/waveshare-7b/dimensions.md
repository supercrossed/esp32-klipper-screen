# Waveshare 7B board dimensions

Reference dimensions for designing a case for this board. All values are in millimetres.

**Front view** means looking at the screen. Waveshare draws the board from the back, which
mirrors it left to right: whatever is on the right edge of the rear drawing is on the
**left** edge when you look at the screen. The top stays the top.

Each value is marked:
- **drawing**: a dimension printed on Waveshare's drawing;
- **derived**: worked out from drawing dimensions;
- **scaled**: measured off the drawing image, about ±1 mm;
- **estimate**: not on any drawing, so measure it on a real board.

## ESP32-P4-WIFI6-Touch-LCD-7B (7", 1024 × 600)

Product page: <https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7b.htm>. Wiki: <https://docs.waveshare.com/ESP32-P4-WIFI6-Touch-LCD-7B>.
Drawing: [images/waveshare-7b-drawing.png](images/waveshare-7b-drawing.png). Waveshare offers no 3D model and gives no thickness figures.

### Glass (front view)
| What | Value | Source |
|---|---|---|
| Glass outline | 164.28 × 99.17 | drawing |
| Active area | 154.58 × 86.42 | drawing |
| Border left / right | 3.06 / 6.65 | drawing |
| Border top / bottom | 4.02 / 8.73 | drawing |

The active area is **not** centred on the glass. The bottom border is wider, because the FPC is there.

### PCB
| What | Value | Source |
|---|---|---|
| PCB outline | 164.00 × 97.00 | drawing |
| Mounting holes, centre to centre | 156.00 × 89.00 | drawing |
| Hole inset from each PCB edge | 4.00 | derived, assumes the holes are symmetric |

The PCB is almost as big as the glass. Its exact position behind the glass isn't on the drawing.

### Edge connectors (positions measured along the edge)
**Left edge, front view** (right edge on the rear drawing):

| Part | Position | Source |
|---|---|---|
| ON/OFF slide switch | 10.68 below the PCB top | drawing |
| USB-A (USB-OTG) | 40.76 above the PCB bottom | derived (13.57 + 15.28 + 11.91) |
| USB-C (USB) | 28.85 above the PCB bottom | derived (13.57 + 15.28) |
| USB-C (USB TO UART) | 13.57 above the PCB bottom | drawing |

**Right edge, front view** (left edge on the rear drawing):

| Part | Position | Source |
|---|---|---|
| Two small side buttons (BOOT / RST) | near the top: 9.07 below the top, and 4.39 further down | drawing, but which feature each dimension measures is unclear |
| RS485 connector (PH2.0, 4-pin) | 23.84 above the PCB bottom | drawing |
| CAN connector (PH2.0, 4-pin) | 38.75 above the PCB bottom | derived (23.84 + 14.91) |
| UART and I2C connectors (PH2.0, 4-pin) | above CAN, same spacing | scaled |

**Top edge:**
- SPK, RTC cell, BAT (MX1.25) and C6-UART connectors, and the C6 module.
- BAT connector: about 56 from the PCB left edge (front view). Scaled.

**Bottom edge:**
- Two 12-pin PH2.0 GPIO headers, MIC1 and MIC2.
- microSD slot: about 69–87 from the PCB left edge (front view). Scaled. It sticks out slightly past the PCB edge.

### Back of the board
- A 60 × 42 rectangle is marked on the back (drawing). It sits about 22–64 from the PCB left edge (front view) and 21–82 below the PCB top (scaled). Waveshare's wiki calls it the "Reserved Area: for placing a rechargeable battery". The BAT connector is MX1.25.
- The camera connector (15-pin, 1.0 mm pitch, MIPI-CSI) is near the middle, about 27 below the PCB top (scaled), with its cable leaving upwards. The **-C** version of the board comes with an OV5647 camera.

### Depth (from the contributor's 7B case in PR #3)
These come from measuring the shell meshes in [@IGLO70's 7B case](../waveshare-7b-rear-camera-iglo70/Readme.md), not from Waveshare:

| What | Value | Source |
|---|---|---|
| Their glass pocket | 165.25 × 100.0, 5.5 deep | measured from their 3MF |
| Their posts at the 4 mounting holes reach | ~12.8 behind the glass front | measured from their 3MF, assumes the shells meet at their rims |
| Their inner back face | ~21 behind the glass front | same |

So: the glass and LCD are about 5.5 or less. The screw mounts end about 12.8 behind the glass front. All parts fit within about 21 behind the glass front. Estimate: check these on a real board.
