# Cases

There are 3D-printable desk cases for two of the boards. Each folder has its own build guide, print files and pictures.

| | [5″ desk case](waveshare-5in/README.md) | [7B desk case](waveshare-7b/README.md) | [7B case with rear camera](waveshare-7b-rear-camera-iglo70/Readme.md) |
|---|---|---|---|
| | ![5″ case](waveshare-5in/images/build-01-finished-front.png) | ![7B case](waveshare-7b/images/build-01-finished-front.png) | ![@IGLO70's 7B case](waveshare-7b-rear-camera-iglo70/pictures/20261209_145745.jpg) |
| **Board** | ESP32-P4-WIFI6-Touch-LCD-5 | ESP32-P4-WIFI6-Touch-LCD-7B | ESP32-P4-WIFI6-Touch-LCD-7B |
| **Style** | Leans back 20°, magnetic bezel | Same style as the 5″ | Flat shell with an arm adapter, by @IGLO70 |
| **Size (W × D × H)** | 148 × 53 × 82 mm | 193 × 75 × 112 mm | see its guide |
| **Camera** | Optional camera backs (firmware support is experimental on the 5″) | Optional camera backs | Camera built in, facing backwards |
| **Status** | Printed and built | **Not test-printed yet** | Printed, built and tested by its author |
| **Made in** | Fusion (STEP included) | Fusion (STEP included) | SolidCraft (`.sc` source included) |
| **Guide** | [English](waveshare-5in/README.md) | [English](waveshare-7b/README.md) | German, with an English summary |

Both desk cases come with three bodies: a plain one, one with a camera port for the board's own camera (with @IGLO70's carrier and clamp), and one for an Arducam OV5647 5MP camera board. Print one of them.

## Folders

```
case/
├── README.md                          this page, and the combined parts list
├── waveshare-5in/                     5″ desk case
│   ├── README.md                      build guide
│   ├── dimensions.md                  the 5″ board's measurements
│   ├── print-files/                   3MF print files + STEP assembly
│   └── images/                        build-guide pictures
├── waveshare-7b/                      7B desk case
│   ├── README.md                      build guide
│   ├── dimensions.md                  the 7B board's measurements, with Waveshare's drawing
│   ├── print-files/
│   └── images/
└── waveshare-7b-rear-camera-iglo70/   @IGLO70's 7B case (from PR #3)
    ├── Readme.md                      guide (German, English summary at the end)
    ├── *.3mf                          Cura print projects (Anycubic Vyper / PETG profiles)
    ├── Displaygehaeuse_V1_Probemontage.sc   SolidCraft source
    └── pictures/                      photos of the printed case
```

The print files for both desk cases are also attached to every [release](https://github.com/supercrossed/esp32-klipper-screen/releases/latest), one zip per case.

---

## Parts list (BOM)

### Printed parts

| Part | 5″ desk case | 7B desk case | Print orientation |
|---|---|---|---|
| Front frame | 1 × `esp32-p4-case-front-frame.3mf` | 1 × `esp32-p4-7b-case-front-frame.3mf` | Face up, flat back on the bed |
| Body, plain **or** | 1 × `esp32-p4-case-body.3mf` | 1 × `esp32-p4-7b-case-body.3mf` | Standing on its closed back |
| Body with camera port **or** | 1 × `esp32-p4-case-body-camera.3mf` | 1 × `esp32-p4-7b-case-body-camera.3mf` | Standing on its closed back |
| Body for an Arducam camera board | 1 × `esp32-p4-case-body-arducam.3mf` | 1 × `esp32-p4-7b-case-body-arducam.3mf` | Standing on its closed back |
| Bezel | 1 × `esp32-p4-case-bezel.3mf` | 1 × `esp32-p4-7b-case-bezel.3mf` | Face up |
| Display brackets | 4 × `esp32-p4-case-brackets.3mf` | 4 × `esp32-p4-7b-case-brackets.3mf` | Flat plate on the bed, legs up |
| Button plungers | 3 × `esp32-p4-case-buttons.3mf` | — (the 7B's buttons are reached through side openings) | Lying on the flat side of the "D" |
| Camera carrier *(camera back only)* | 1 × `AV_Kameratraeger-petgV2.3mf` | 1 × `AV_Kameratraeger-petgV2.3mf` | As in @IGLO70's file |
| Camera clamp *(camera back only)* | 1 × `AV_Kameraklemme-petgV2.3mf` | 1 × `AV_Kameraklemme-petgV2.3mf` | As in @IGLO70's file |

No part needs supports. The camera carrier and clamp are in [@IGLO70's folder](waveshare-7b-rear-camera-iglo70/).

**Print settings:** PLA or PETG, 0.2 mm layers, 3 walls, 15–20% infill.

### Hardware

| Part | 5″ | 7B | Where it goes |
|---|---|---|---|
| M3 heat-set insert, 5 mm OD, 5–9 mm long | 4 | 4 | Body joint columns |
| M3 heat-set insert, 5 mm OD, 4 mm long | 4 | 4 | Back of the front frame |
| M3×10 or M3×12 countersunk screw | 4 | 4 | Front frame to body, hidden under the bezel |
| M3×12 socket-head screw | 4 | 4 | Brackets to front frame |
| M3×6 or M2.5×6 socket-head screw | 4 | 4 | Brackets to the display's corner mounts (check your board's thread) |
| 6×2 mm neodymium magnet | 8 | 8 | 4 in the frame, 4 in the bezel |
| 18650 cell or flat LiPo pouch, MX1.25 lead *(optional)* | 1 | 1 | Battery cradle |
| **Camera back only:** | | | |
| M2×10 screw + M2 nut, or M2×8 self-tapping screw | 2 | 2 | Camera carrier to the back wall |
| M2×5 self-tapping screw | 2 | 2 | Camera clamp to the carrier |
| OV5647 camera for the board | 1 | 1 | Comes with the "-C" version of each board |
| Longer 15-pin camera cable *(if the stock one doesn't reach)* | 0.5 mm pitch | 1.0 mm pitch | Camera to the board's camera connector |

| **Arducam camera back only:** | | | |
| M2×5 self-tapping screw | 4 | 4 | Camera board to the bosses inside the back wall |
| Arducam OV5647 5MP camera board (UC-A11 drawing) | 1 | 1 | Not tested on either board yet |
| 22-pin (0.5 mm) to 15-pin camera cable, 15-pin end: | 0.5 mm pitch (less common) | 1.0 mm pitch (the Raspberry Pi 5 / Zero cable) | Camera to the board's camera connector |

The M2 screw sizes for the camera carrier and clamp are estimated from the parts' holes. @IGLO70's files don't list screws.

**Tools:** a soldering iron for the heat-set inserts, 2 and 2.5 mm hex keys, superglue for the magnets, and VHB or foam tape for the battery.

For @IGLO70's case, see [its guide](waveshare-7b-rear-camera-iglo70/Readme.md). Its 3MF files are Cura projects with profiles for an Anycubic Vyper and PETG; adapt them for your printer.

---

## Camera back: what to know

- **Firmware:** the camera is tested on the 7B. On the 5″ the firmware supports it but nobody has tested it with a camera yet, so it's marked experimental on the screen.
- **Cable length:** in the desk cases the back wall is further from the board's camera connector than in @IGLO70's flat case. The camera's own cable may not reach. If it doesn't, buy a longer cable of the pitch shown above.
- **Orientation:** the camera faces backwards, so set the picture to **180°** in **Settings → Panel camera**.
- **Fit on the 5″:** the port and carrier are sized for the 7B's camera module. Check the 5″ camera module fits the carrier before printing the camera body.
- **Arducam back:** for an Arducam OV5647 5MP board instead of Waveshare's camera. It needs a 22-pin to 15-pin cable and isn't test-printed. See the [5″](waveshare-5in/README.md#optional-arducam-camera-back) or [7B](waveshare-7b/README.md#optional-arducam-camera-back) guide.

Setting the camera up in Mainsail or Fluidd is covered in [the 7B guide](../docs/WAVESHARE_7B.md#optional-onboard-camera).

## Changing the designs

Each desk case folder has a STEP assembly you can open in any CAD program. The Fusion scripts that generate them aren't in the repo. Ask in an issue if you want them. @IGLO70's design is editable in SolidCraft from the `.sc` file.
