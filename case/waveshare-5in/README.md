# 5″ desk case: build guide

[All cases](../README.md) · **5″ case** · [7B case](../waveshare-7b/README.md) · [7B case with rear camera (@IGLO70)](../waveshare-7b-rear-camera-iglo70/Readme.md)

A printed desk case for the **Waveshare ESP32-P4-WIFI6-Touch-LCD-5** running ESP32 Klipper Screen. The screen sits in landscape, leaning back 20°. A magnetic bezel covers the screen border, and there's room inside for a battery.

| Front | Back |
|---|---|
| ![Finished case, front](images/build-01-finished-front.png) | ![Finished case, back](images/build-02-finished-back.png) |

## Download

The print files are in [`print-files/`](print-files/), and attached to every [release](https://github.com/supercrossed/esp32-klipper-screen/releases/latest):

| File | What it is |
|---|---|
| [`esp32-p4-case-front-frame.3mf`](print-files/esp32-p4-case-front-frame.3mf) | Front frame (holds the display) |
| [`esp32-p4-case-body.3mf`](print-files/esp32-p4-case-body.3mf) | Body (battery, USB-C slot, buttons) |
| [`esp32-p4-case-body-camera.3mf`](print-files/esp32-p4-case-body-camera.3mf) | **Or** the body with a camera port in the back. See [Optional: camera back](#optional-camera-back) |
| [`esp32-p4-case-bezel.3mf`](print-files/esp32-p4-case-bezel.3mf) | Magnetic bezel |
| [`esp32-p4-case-brackets.3mf`](print-files/esp32-p4-case-brackets.3mf) | 4 display brackets |
| [`esp32-p4-case-buttons.3mf`](print-files/esp32-p4-case-buttons.3mf) | 3 button plungers |
| [`esp32-p4-case-assembly.step`](print-files/esp32-p4-case-assembly.step) | Full assembly, for editing in your own CAD |

The board's measurements are in [dimensions.md](dimensions.md).

---

## What you need

### Printed parts
Every part prints without supports.

| File | Qty | Print orientation |
|---|---|---|
| `esp32-p4-case-front-frame.3mf` | 1 | Face up, flat back on the bed |
| `esp32-p4-case-body.3mf` **or** `esp32-p4-case-body-camera.3mf` | 1 | Standing on its closed back |
| `esp32-p4-case-bezel.3mf` | 1 | Face up |
| `esp32-p4-case-brackets.3mf` | 4 | Flat plate on the bed, legs up |
| `esp32-p4-case-buttons.3mf` | 3 | Lying on the flat side of the "D" |

![Printed parts](images/build-03-printed-parts.png)

Suggested settings are PLA or PETG, 0.2 mm layers, 3 walls and 15–20% infill. The only overhangs are a few short bridges (the USB notch, the button-hole tops and the magnet pocket roofs), and any slicer handles those.

### Hardware

| Qty | Part | Where it goes |
|---|---|---|
| 4 | M3 heat-set insert, 5 mm OD, about 5–9 mm long | Body joint columns |
| 4 | M3 heat-set insert, 5 mm OD, **4 mm long** | Back of the front frame |
| 4 | M3×10 or M3×12 countersunk screw | Front frame to body (hidden under the bezel) |
| 4 | M3×12 socket-head screw | Brackets to front frame |
| 4 | M3×6 (or M2.5×6) socket-head screw | Brackets to the display's screw mounts |
| 8 | 6×2 mm neodymium magnet | 4 in the frame recess, 4 in the bezel |
| 1 | 18650 cell or a flat LiPo pouch, optional | Battery cradle, with an MX1.25 lead to the board's BAT connector |

One cell is all it takes: the board charges it from USB and stops at full (4.2 V), and the screen turns itself off before the cell runs flat. A protected cell is preferred but not required. The one thing to know: switched off with **POWER**, the board still draws a little current, so unplug an unprotected cell if you store the screen for weeks.

### Tools
- Soldering iron with a heat-set insert tip, or a plain conical tip
- 2 mm and 2.5 mm hex keys
- Superglue or a dab of epoxy for the magnets
- VHB or foam tape for the battery

---

## 1. Melt the inserts into the body

Melt the four longer inserts into the joint columns inside the body, working from the open front. Push each one in until it's flush with the front edge.

The columns lean back 20° to match the screen. Keep the iron square to the front edge, not vertical, so the inserts go in straight.

![Inserts into the body](images/build-04-body-inserts.png)

## 2. Melt the inserts into the front frame

Turn the front frame over and melt the four **short** (4 mm) inserts into the holes on its back face. The frame is only 6 mm thick here, so use light pressure and stop as soon as each insert is flush. Pushing further can bulge the skin under the bezel recess.

![Inserts into the front frame](images/build-05-frame-inserts.png)

## 3. Glue in the magnets

Do this after the inserts, so the iron's heat doesn't soften the glue.

Glue four magnets into the pockets in the frame's bezel recess.

![Magnets into the frame](images/build-06-frame-magnets.png)

Then glue four magnets into the back of the bezel. **Check the polarity before the glue sets.** Hold each bezel magnet against its frame magnet first, so every pair attracts.

![Magnets into the bezel](images/build-07-bezel-magnets.png)

## 4. Fit the display into the frame

Lay the front frame face down on a soft cloth. Drop the display in glass-first, so the glass sits in the pocket and rests on the ledge. The USB-C ports go on the side with the notch.

![Display into the frame](images/build-08-display-into-frame.png)

## 5. Screw on the brackets

Each bracket sits flat on one of the display's four screw mounts. Its leg lands on a brass insert in the frame.

1. Screw each bracket to the display with an M3×6 (or M2.5×6) screw.
2. Screw its leg into the frame insert with an M3×12.

Snug both up evenly. Don't crank them: the display only needs holding, not clamping.

![Brackets and screws](images/build-09-brackets.png)

![Frame assembly finished](images/build-10-frame-assembly.png)

## 6. Fit the buttons and the battery

From the open front of the body, push the three buttons up into their guides with the flat side facing the front. The flat keys the D-shaped holes, so they only go in one way. Their flanges stop them falling out once the display is in.

If you're using a battery, lay it in its cradle on the floor and fix it with a strip of VHB or foam tape. Route the lead so it reaches the board's **BAT** connector.

![Buttons and battery](images/build-11-buttons-battery.png)

## 7. Join the frame to the body

1. Plug the battery into the board.
2. Offer the frame assembly up to the body. The three switches at the top edge of the PCB should line up under the button nubs.
3. Fix the frame with four countersunk M3 screws through the bezel recess into the body inserts. The bezel will hide them.

![Join the frame to the body](images/build-12-join-frame-to-body.png)

## 8. Fit the bezel

Press the bezel into the recess, and the magnets will pull it home. To take it off, lift it at the finger notch in the bottom rim.

![Bezel on](images/build-13-bezel.png)

## Done

The buttons give you POWER, BOOT and RESET from the top of the case, and the USB-C ports are open on the right-hand side.

![Button detail](images/build-14-buttons-detail.png)

On battery, hold **POWER** to turn the screen off or on. The PWR light on the back of the board stays on while it's off and draws a little from the battery, so unplug the battery if you store the screen for a long time.

Next, [install the firmware](../../docs/INSTALL.md) if you haven't yet. You can still reach the USB-C port with the case closed.

---

---

## Optional: camera back

The **5″-C** version of the board comes with an OV5647 camera. The camera back lets it look out through the back of the case, for example at a printer behind the screen. To use it, print `esp32-p4-case-body-camera.3mf` instead of the plain body. It's the same body with a camera port in the back wall, to the right of the vents as seen from the back.

| Front | Back |
|---|---|
| ![Camera carrier going into the camera body](images/build-15-camera-carrier.png) | ![Finished camera back](images/build-16-camera-back.png) |

**Before you print it, know that:**
- **The firmware support for the 5″ camera is new and untested.** The camera works on the 7B. The 5″ has the same wiring as far as Waveshare's board package shows, but nobody has tried a camera on a 5″ yet. Settings → Panel camera marks it as experimental.
- **The port is sized for the 7B-C camera.** It uses @IGLO70's camera carrier and clamp, which were made for that camera. Check that your 5″-C camera fits them before you print the body.
- **The cable may be too short.** The board's camera connector is on the back of the board, and the port is up to about 35 mm away. If the camera's own ribbon cable doesn't reach, use a longer 15-pin cable with **0.5 mm** pitch (the 5″'s connector).

**Extra parts:**

| Qty | Part | Notes |
|---|---|---|
| 1 | Camera carrier, `AV_Kameratraeger-petgV2.3mf` | Printed, from [@IGLO70's folder](../waveshare-7b-rear-camera-iglo70/) |
| 1 | Camera clamp, `AV_Kameraklemme-petgV2.3mf` | Printed, from the same folder |
| 2 | M2×10 screw + M2 nut, or M2×8 self-tapping screw | Carrier to the back wall, from outside |
| 2 | M2×5 self-tapping screw | Clamp to the carrier |
| — | Longer 15-pin camera cable, 0.5 mm pitch | Only if the camera's own cable doesn't reach |

@IGLO70's files list no screws. These sizes are estimated from the parts' holes.

**Fitting it:**
1. Lay the camera face up in the carrier's pocket. Put the clamp over it, with the lens through its hole, and screw the clamp to the carrier with the two short screws.
2. Plug the ribbon cable into the camera first.
3. From inside the body, hold the carrier against the back wall with the clamp in the window. Screw it on with the two M2 screws through the holes beside the window.
4. Build the rest of the case as above. Before you join the frame to the body (step 7), plug the camera cable into the board's camera connector, with the contacts the right way round.
5. On the screen, go to **Settings → Panel camera**, turn it on and pick **180°** rotation if the picture is upside down.

### Changing the design
To modify the case, open the [STEP file](print-files/esp32-p4-case-assembly.step) in any CAD program.
