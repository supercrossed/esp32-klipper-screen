# 7B desk case

A desk case for the **Waveshare ESP32-P4-WIFI6-Touch-LCD-7B** ([product page](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7b.htm)), in the same style as the
[5" case](README.md): the screen leans back 20°, the edges are rounded, a magnetic bezel covers
the glass border and the screws, and there's room inside for a battery.

| Front | Inside (frame and bezel removed) | Back |
|---|---|---|
| ![Front](export-7b/preview-front.png) | ![Inside](export-7b/preview-inside.png) | ![Back](export-7b/preview-back.png) |

The Fusion script `fusion/EspP4Case7B/EspP4Case7B.py` builds every part. It writes the print
files to [`export-7b/`](export-7b/), and every release has them attached. The board dimensions it uses are in [`dimensions/`](dimensions/README.md).

**Not test-printed yet.** Some of the 7B's depths aren't on Waveshare's drawing (see
[Check before printing](#check-before-printing)). Print the front frame on its own first and test-fit the display.

## Parts

| File | Qty | Print orientation |
|---|---|---|
| `esp32-p4-7b-case-front-frame.3mf` | 1 | Face up, back on the bed |
| `esp32-p4-7b-case-body.3mf` | 1 | Standing on its closed back |
| `esp32-p4-7b-case-bezel.3mf` | 1 | Face up |
| `esp32-p4-7b-case-brackets.3mf` | 4 | Flat plate on the bed, legs up |
| `esp32-p4-7b-case-assembly.step` | — | Full assembly, for editing in other CAD programs |

No part needs supports.
- The side openings run out through the body's open front edge, so they have no bridges.
- The only bridges are the roofs of the bezel's magnet pockets, the same as on the 5".

The case is 193 mm wide, 75 mm deep and 112 mm tall.

## Hardware

The same as the 5" case:
- 4 × M3 heat-set inserts, 5 mm OD, 5–9 mm long, for the body's joint columns.
- 4 × M3 heat-set inserts, 5 mm OD, **4 mm long**, for the back of the front frame.
- 4 × M3×10 or M3×12 countersunk screws: front frame to body, hidden under the bezel.
- 4 × M3×12 socket-head screws: brackets to the front frame.
- 4 × screws for the display's corner mounts. **Check their thread first** (see below).
- 8 × 6×2 mm magnets.
- Optional battery:
  - an 18650 in the cradle, or
  - a flat LiPo, either on the floor or in the 60 × 42 mm area on the back of the board, which Waveshare reserves for a rechargeable battery.

The board's BAT connector is MX1.25.

The build steps are the same as the [5" guide](README.md). The 7B has no top buttons, so skip the button plungers.

## How it differs from the 5" case

- **No top buttons.** The 7B's controls are on its sides:
  - left side: the ON/OFF slide switch;
  - right side: the small BOOT and RST buttons.

  Each has its own opening, and you can reach the switch with a fingertip.
- **USB opening on the left** (seen from the front). One rounded slot covers the USB-A (OTG) port and both USB-C ports.
- **No ledge behind the glass.** The 7B's PCB is almost as big as its glass, so the glass pocket goes right through the frame. The bezel holds the display from the front, and the brackets hold it from behind.
- **All four bracket feet go sideways** into the side borders. The frame screws are placed per side, so no column sits in front of a side opening or the right-hand PH2.0 connectors (I2C, UART, CAN, RS485).
- **More room at the back.** There's about 12 mm between the deepest parts of the board and the back wall, and about 14 mm behind the bracket screws. Below the display there's room for the 18650 or a LiPo and for cables.
- **Cable notch** in the bottom of the back wall, behind the right-hand connectors, for leads that go outside.
- **The bezel window is off-centre**, because the 7B's active area is: its glass border is 3.06 / 6.65 mm at the sides and 4.02 / 8.73 mm at the top and bottom.

The 7B's camera (it comes with the **-C** version of the board) isn't catered for. It stays inside the case on its short cable. For a
camera that looks out through the back, use [@IGLO70's 7B case](ESP32-P4-WIFI6-Touch-LCD-7B/Readme.md).

## Check before printing

These values are near the top of the script. They aren't on Waveshare's drawing, so they're estimates:

| Parameter | Value | What to measure |
|---|---|---|
| `GLASS_T` | 5.5 | Thickness of the glass and LCD at the glass edge |
| `MOUNT_DEPTH` | 12.8 | From the glass front to the back face of the corner screw mounts |
| `STACK` | 21.0 | From the glass front to the deepest part on the back. This is probably the USB-A port. |
| `PCB_OFF_BOTTOM` | 1.085 | Where the PCB sits vertically behind the glass. The script assumes it's centred. |
| `USB_SLOT`, `SWITCH_FROM_TOP`, `BUTTON_SLOT` | see script | Side-opening positions. The USB and switch positions come from the drawing. The BOOT/RST position is less certain. |

`GLASS_T`, `MOUNT_DEPTH` and `STACK` come from measuring the shells of [@IGLO70's 7B case](ESP32-P4-WIFI6-Touch-LCD-7B/Readme.md). Waveshare publishes no thickness figures.

The corner mounts are 4 mm in from each PCB edge (156 × 89 mm pitch). The brackets have 3.4 mm
clearance holes, which suit M3 or M2.5. Check which thread your board's mounts take.

## Run it

1. In Fusion, open **Utilities → Scripts and Add-Ins** and click **+**.
2. Choose **Script or add-in from device**, pick `case/fusion/EspP4Case7B`, then click **Run**.

A message box shows:
- the case size;
- the room left behind the display;
- the interference check, which covers the side openings and the screws as well as the 5" checks.
