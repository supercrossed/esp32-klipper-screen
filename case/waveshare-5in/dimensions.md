# Waveshare 5″ board dimensions

Reference dimensions for designing a case for this board. All values are in millimetres.

**Front view** means looking at the screen. Waveshare draws the board from the back, which
mirrors it left to right: whatever is on the right edge of the rear drawing is on the
**left** edge when you look at the screen. The top stays the top.

Each value is marked:
- **drawing**: a dimension printed on Waveshare's drawing;
- **derived**: worked out from drawing dimensions;
- **scaled**: measured off the drawing image, about ±1 mm;
- **estimate**: not on any drawing, so measure it on a real board.

## ESP32-P4-WIFI6-Touch-LCD-5 (5", 720 × 1280)

Product page: <https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-5.htm>. The figures below are copied from Waveshare's drawing for this board.

### Glass (front view)
| What | Value | Source |
|---|---|---|
| Glass outline | 126.90 × 70.70 | drawing |
| Active area | 110.32 × 62.28 | drawing |
| Active area position | roughly centred, not dimensioned | scaled |

The glass corners are rounded.

### PCB
| What | Value | Source |
|---|---|---|
| PCB outline | 118.50 × 64.50 | drawing |
| Mounting holes | 3.25 from the PCB side edge, 3.75 from the top/bottom edge | drawing |

On the rear drawing the PCB sits towards the left of the glass. Seen from the front, there is
more glass to the left of the PCB (`PCB_OFF_LEFT` = 7.5 in the case script, estimate).

### Edge parts
**Right edge, front view** (left edge on the rear drawing), two USB-C ports:

| Part | Position | Source |
|---|---|---|
| USB TO UART | 23.27 below the PCB top | drawing |
| USB | 41.22 below the PCB top | derived (23.27 + 17.95) |
| USB, from the bottom | 23.27 above the PCB bottom | drawing |
| PWR LED | next to the lower USB port | — |

**Top edge**: three side-push switches.

| Part | Position | Source |
|---|---|---|
| POWER | 27.51 from the PCB left edge, front view | derived (22.37 + 5.14) |
| BOOT | 39.19 from the PCB left edge, front view | derived, 11.68 pitch |
| RESET | 50.87 from the PCB left edge, front view | derived, 11.68 pitch |
| microSD slot | top edge, rear-left half | — |
| C6-UART header | top edge | — |

**Bottom edge:**
- 2 × 20 pin header, 2.54 pitch. Its end pin is 14.17 from the PCB edge (front-view left).
- BAT (MX1.25) connector.

**Camera:** a MIPI-CSI connector (15-pin, **0.5 mm** pitch; the 7B's is 1.0 mm), per Waveshare's wiki. Its position isn't on the drawing. The **-C** version of the board comes with an OV5647 camera.

**Corner:** the C6 module's antenna is 13.70 tall, at the top corner on the front-view left.

### Depth (measured on the real board, used by the 5" case)
| What | Value | Source |
|---|---|---|
| Screw mounts end | 12.0 behind the glass front | measured |
| Deepest part (header pins) | ~16 behind the glass front | estimate |
| Glass and LCD | ~5.0 | estimate |

The [5″ case](README.md) uses these figures.
