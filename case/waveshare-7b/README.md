# 7B desk case: build guide

[All cases](../README.md) · [5″ case](../waveshare-5in/README.md) · **7B case** · [7B case with rear camera (@IGLO70)](../waveshare-7b-rear-camera-iglo70/Readme.md)

A desk case for the **Waveshare ESP32-P4-WIFI6-Touch-LCD-7B** ([product page](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7b.htm)), in the same style as the [5″ case](../waveshare-5in/README.md). The screen leans back 20°, a magnetic bezel covers the glass border and the screws, and there's room inside for a battery and cables.

| Front | Back |
|---|---|
| ![Finished case, front](images/build-01-finished-front.png) | ![Finished case, back](images/build-02-finished-back.png) |

**Not test-printed yet.** Some of the 7B's depths aren't on Waveshare's drawing (see [Check before printing](#check-before-printing)). Print the front frame on its own first and test-fit the display.

## Download

The print files are in [`print-files/`](print-files/), and in `case-7b-print-files.zip` with every [release](https://github.com/supercrossed/esp32-klipper-screen/releases/latest):

| File | What it is |
|---|---|
| [`esp32-p4-7b-case-front-frame.3mf`](print-files/esp32-p4-7b-case-front-frame.3mf) | Front frame (holds the display) |
| [`esp32-p4-7b-case-body.3mf`](print-files/esp32-p4-7b-case-body.3mf) | Body (battery, side openings, vents) |
| [`esp32-p4-7b-case-body-camera.3mf`](print-files/esp32-p4-7b-case-body-camera.3mf) | **Or** the body with a camera port in the back. See [Optional: camera back](#optional-camera-back) |
| [`esp32-p4-7b-case-body-arducam.3mf`](print-files/esp32-p4-7b-case-body-arducam.3mf) | **Or** the body for an Arducam OV5647 camera board. See [Optional: Arducam camera back](#optional-arducam-camera-back) |
| [`esp32-p4-7b-case-bezel.3mf`](print-files/esp32-p4-7b-case-bezel.3mf) | Magnetic bezel |
| [`esp32-p4-7b-case-brackets.3mf`](print-files/esp32-p4-7b-case-brackets.3mf) | 4 display brackets |
| [`esp32-p4-7b-case-assembly.step`](print-files/esp32-p4-7b-case-assembly.step) | Full assembly, for editing in your own CAD |

The board's measurements are in [dimensions.md](dimensions.md).

---

## What you need

### Printed parts
Every part prints without supports. The side openings run out through the body's open front edge, so they have no bridges. The only bridges are the roofs of the bezel's magnet pockets.

| File | Qty | Print orientation |
|---|---|---|
| `esp32-p4-7b-case-front-frame.3mf` | 1 | Face up, flat back on the bed |
| `esp32-p4-7b-case-body.3mf` **or** `esp32-p4-7b-case-body-camera.3mf` **or** `esp32-p4-7b-case-body-arducam.3mf` | 1 | Standing on its closed back |
| `esp32-p4-7b-case-bezel.3mf` | 1 | Face up |
| `esp32-p4-7b-case-brackets.3mf` | 4 | Flat plate on the bed, legs up |

![Printed parts](images/build-03-printed-parts.png)

Suggested settings are PLA or PETG, 0.2 mm layers, 3 walls and 15–20% infill. The case is 193 mm wide, 75 mm deep and 112 mm tall, so check it fits your bed standing up.

### Hardware

| Qty | Part | Where it goes |
|---|---|---|
| 4 | M3 heat-set insert, 5 mm OD, about 5–9 mm long | Body joint columns |
| 4 | M3 heat-set insert, 5 mm OD, **4 mm long** | Back of the front frame |
| 4 | M3×10 or M3×12 countersunk screw | Front frame to body (hidden under the bezel) |
| 4 | M3×12 socket-head screw | Brackets to front frame |
| 4 | M3×6 or M2.5×6 socket-head screw | Brackets to the display's corner mounts. **Check the thread first** (see below) |
| 8 | 6×2 mm neodymium magnet | 4 in the frame recess, 4 in the bezel |
| 1 | 18650 cell or a flat LiPo pouch, optional | Battery cradle, or the 60 × 42 mm area Waveshare marks on the back of the board. The BAT connector is MX1.25 |

The firmware has no battery gauge for the 7B yet, so the screen won't show the battery's charge.

### Tools
- Soldering iron with a heat-set insert tip, or a plain conical tip
- 2 mm and 2.5 mm hex keys
- Superglue or a dab of epoxy for the magnets
- VHB or foam tape for the battery

---

The steps are the same as for the [5″ case](../waveshare-5in/README.md). The notes under each step say where the 7B is different.

## 1. Melt the inserts into the body

Melt the four longer inserts into the joint columns inside the body, working from the open front. Push each one in until it's flush with the front edge. Keep the iron square to the front edge, not vertical: the columns lean back 20°.

**7B:** the columns aren't in matching pairs. There are two on the left, high up, and two on the right, one high and one low. That keeps them clear of the side openings.

![Inserts into the body](images/build-04-body-inserts.png)

## 2. Melt the inserts into the front frame

Turn the front frame over and melt the four **short** (4 mm) inserts into the holes on its back face. Use light pressure and stop as soon as each insert is flush.

![Inserts into the front frame](images/build-05-frame-inserts.png)

## 3. Glue in the magnets

Do this after the inserts, so the iron's heat doesn't soften the glue. Glue four magnets into the pockets in the frame's bezel recess.

![Magnets into the frame](images/build-06-frame-magnets.png)

Then glue four magnets into the back of the bezel. **Check the polarity before the glue sets.** Hold each bezel magnet against its frame magnet first, so every pair attracts.

![Magnets into the bezel](images/build-07-bezel-magnets.png)

## 4. Fit the display into the frame

Lay the front frame face down on a soft cloth. Drop the display in glass-first.

**7B:** there's no ledge behind the glass, because the 7B's board is almost as big as its glass. The glass rests on the bezel side of the pocket, and the brackets hold it from behind (next step). The USB ports and the power switch go on the **left** side as seen from the front, so on the right when the frame is face down. The bezel window is off-centre to match the 7B's screen, so the frame only fits one way round.

![Display into the frame](images/build-08-display-into-frame.png)

## 5. Screw on the brackets

Each bracket sits flat on one of the display's four corner mounts. Its leg reaches sideways to a brass insert in the frame.

1. Screw each bracket to the display with an M3×6 (or M2.5×6) screw.
2. Screw its leg into the frame insert with an M3×12.

Snug both up evenly. Don't crank them: the display only needs holding, not clamping.

**7B:** all four legs go sideways into the side borders. On the 5″ the bottom ones point down.

![Brackets and screws](images/build-09-brackets.png)

![Frame assembly finished](images/build-10-frame-assembly.png)

## 6. Fit the battery

If you're using a battery, lay it in its cradle on the floor and fix it with a strip of VHB or foam tape. Route the lead so it reaches the board's **BAT** connector, which is on the top edge of the board.

**7B:** there are no buttons to fit. A flat LiPo can also go in the 60 × 42 mm area on the back of the board.

![Battery](images/build-11-battery.png)

**Cables:** leads to the side connectors (I2C, UART, CAN, RS485) can leave the case through the notch at the bottom of the back wall.

## 7. Join the frame to the body

1. Plug in the battery and any other cables.
2. Offer the frame assembly up to the body. The USB ports and the power switch should line up with the openings on the left, and the BOOT/RST buttons with the small opening on the right.
3. Fix the frame with four countersunk M3 screws through the bezel recess into the body inserts. The bezel will hide them.

![Join the frame to the body](images/build-12-join-frame-to-body.png)

## 8. Fit the bezel

Press the bezel into the recess, and the magnets will pull it home. To take it off, lift it at the finger notch in the bottom rim.

![Bezel on](images/build-13-bezel.png)

## Done

**7B:** the controls are on the sides:
- **left side**: the USB ports (one opening for USB-A and both USB-C) and the ON/OFF slide switch, which you can reach with a fingertip;
- **right side**: the small BOOT and RST buttons. Press them with a toothpick or the end of a paper clip.

![Side openings](images/build-14-side-openings.png)

Next, [install the firmware](../../docs/INSTALL.md) if you haven't yet. In the web installer, pick **7B**. You can reach the USB-C ports with the case closed.

---

## Optional: camera back

The **7B-C** version of the board comes with an OV5647 camera. With the camera back it can look out through the back of the case, for example at a printer behind the screen, and the screen can share it as a webcam with Mainsail or Fluidd ([how](../../docs/WAVESHARE_7B.md#optional-onboard-camera)). To use it, print `esp32-p4-7b-case-body-camera.3mf` instead of the plain body. It's the same body with a camera port at the top of the back wall.

| Front | Back |
|---|---|
| ![Camera carrier going into the camera body](images/build-15-camera-carrier.png) | ![Finished camera back](images/build-16-camera-back.png) |

The port uses the camera carrier and clamp from [@IGLO70's 7B case](../waveshare-7b-rear-camera-iglo70/), which he has built and tested with this camera.

**The cable may be too short.** In @IGLO70's flat case the camera sits about 8 mm behind the board. In this case the back wall is about 30 mm behind the camera connector. Waveshare doesn't say how long the camera's cable is. If it doesn't reach, use a longer 15-pin camera cable with **1.0 mm** pitch, the common Raspberry Pi camera cable, or a 15-pin extension.

**Extra parts:**

| Qty | Part | Notes |
|---|---|---|
| 1 | Camera carrier, `AV_Kameratraeger-petgV2.3mf` | Printed, from [@IGLO70's folder](../waveshare-7b-rear-camera-iglo70/) |
| 1 | Camera clamp, `AV_Kameraklemme-petgV2.3mf` | Printed, from the same folder |
| 2 | M2×10 screw + M2 nut, or M2×8 self-tapping screw | Carrier to the back wall, from outside |
| 2 | M2×5 self-tapping screw | Clamp to the carrier |
| — | Longer 15-pin camera cable, 1.0 mm pitch | Only if the camera's own cable doesn't reach |

@IGLO70's files list no screws. These sizes are estimated from the parts' holes.

**Fitting it:**
1. Lay the camera face up in the carrier's pocket. Put the clamp over it, with the lens through its hole, and screw the clamp to the carrier with the two short screws.
2. Plug the ribbon cable into the camera first.
3. From inside the body, hold the carrier against the back wall with the clamp in the window. Screw it on with the two M2 screws through the holes beside the window.
4. Build the rest of the case as above. Before you join the frame to the body (step 7), plug the camera cable into the board's camera connector, with the contacts the right way round.
5. On the screen, go to **Settings → Panel camera** and turn it on. If the picture is upside down, pick **180°** rotation.

---

## Optional: Arducam camera back

A second camera option, for the **Arducam OV5647 5MP camera board** (25 × 23.86 mm, four M2 mounting holes; Arducam's drawing is labelled UC-A11 Rev.B). Print `esp32-p4-7b-case-body-arducam.3mf` instead of the plain body. It's the same body with four screw bosses inside the back wall and a round lens hole at the top of the back wall, above the vents. The board screws onto the bosses lens first, and the lens looks out through the hole.

| Inside | Back |
|---|---|
| ![Arducam board going onto its bosses](images/build-17-arducam-board.png) | ![Finished Arducam back](images/build-18-arducam-back.png) |

**Before you print it, know that:**
- **It isn't test-printed.** The board outline, hole spacing and lens position come from Arducam's drawing. Two values are estimates: the top holes' distance from the top edge (2 mm, scaled from the drawing) and the lens holder's size. The lens hole is 11.5 mm round, which clears a lens holder up to about 8 mm square. Check your board against these before printing.
- **You need a different cable.** This camera has a **22-pin, 0.5 mm** connector. The 7B's camera connector is **15-pin, 1.0 mm**. That's the standard Raspberry Pi 5 / Zero camera cable (22-pin 0.5 mm to 15-pin 1.0 mm). Nobody has tried this camera on this board yet.
- **Firmware:** the camera has the same OV5647 sensor as the 7B-C's own camera, which the firmware supports.

**Extra parts:**

| Qty | Part | Notes |
|---|---|---|
| 1 | Arducam OV5647 5MP camera board | The one on Arducam's UC-A11 drawing |
| 4 | M2×5 self-tapping screw | Board to the bosses, from inside. Longer screws can break through the back wall |
| 1 | 22-pin (0.5 mm) to 15-pin (1.0 mm) camera cable | Camera to the board's camera connector |

**Fitting it:**
1. Plug the 22-pin end of the cable into the camera board first.
2. From inside the body, put the board lens first onto the four bosses, with its connector at the bottom and the lens in the hole.
3. Screw it on with the four M2×5 screws. Stop when the board is snug: the bosses are plastic.
4. Build the rest of the case as above. Before you join the frame to the body (step 7), plug the 15-pin end into the board's camera connector, with the contacts the right way round.
5. On the screen, go to **Settings → Panel camera** and turn it on. If the picture is upside down, pick **180°** rotation.

---

## Check before printing

These values are near the top of the Fusion script. They aren't on Waveshare's drawing, so they're estimates:

| Parameter | Value | What to measure |
|---|---|---|
| `GLASS_T` | 5.5 | Thickness of the glass and LCD at the glass edge |
| `MOUNT_DEPTH` | 12.8 | From the glass front to the back face of the corner screw mounts |
| `STACK` | 21.0 | From the glass front to the deepest part on the back. This is probably the USB-A port. |
| `PCB_OFF_BOTTOM` | 1.085 | Where the PCB sits vertically behind the glass. The script assumes it's centred. |
| `USB_SLOT`, `SWITCH_FROM_TOP`, `BUTTON_SLOT` | see script | Side-opening positions. The USB and switch positions come from the drawing. The BOOT/RST position is less certain. |

`GLASS_T`, `MOUNT_DEPTH` and `STACK` come from measuring the shells of [@IGLO70's 7B case](../waveshare-7b-rear-camera-iglo70/Readme.md). Waveshare publishes no thickness figures.

The corner mounts are 4 mm in from each PCB edge (156 × 89 mm pitch). The brackets have 3.4 mm clearance holes, which suit M3 or M2.5. Check which thread your board's mounts take.

## Changing the design

Open the [STEP file](print-files/esp32-p4-7b-case-assembly.step) in any CAD program. The Fusion script that builds every part isn't in the repo. Ask in an issue if you'd like it.
