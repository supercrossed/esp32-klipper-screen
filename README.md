# ESP32 Klipper Screen

*Made with [Claude](https://claude.ai): the firmware, the docs, and even the CAD for the case. A human still had to hold the screwdriver.*

A small wireless touchscreen that controls **all of your Klipper printers** from one place.
Carry it around the workshop, glance at what every machine is doing, and tap into any printer to control it.

It runs on the Waveshare ESP32-P4 touch displays: [5″](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-5.htm), [7B](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7b.htm), and [7″, 8″ and 10.1″](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7-8-10.1.htm). Nothing needs to be installed on your printers.

[![Release](https://img.shields.io/github/v/release/supercrossed/esp32-klipper-screen)](https://github.com/supercrossed/esp32-klipper-screen/releases/latest)
[![Build](https://github.com/supercrossed/esp32-klipper-screen/actions/workflows/build.yml/badge.svg)](https://github.com/supercrossed/esp32-klipper-screen/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

### **[→ Install it from your browser](https://supercrossed.github.io/esp32-klipper-screen/)**

![The 7B and 5″ screens in their 3D-printed desk cases](docs/images/hero.png)

## What it does

- **All your printers on one screen.** See what each one is printing, how far along it is, when it'll finish, and its temperatures. Give printers nicknames so you know which is which. The screen updates itself: when a new version is out, one tap installs it.
- **Add printers easily.** Search your network, or type in the address.
- **Control a printer.** Start a print from its recent files (with pictures and print times), then pause, resume or cancel it. Fine-tune while printing: Z offset, speed, flow and fan. Set temperatures, home and move the axes, extrude filament, run your macros, or hit the emergency stop.
- **Get told when prints finish.** A banner and a chime when any printer finishes or fails, even if you're looking at another one.
- **History and bed mesh.** Recent jobs with lifetime totals, and a 3D view of the bed mesh you can turn and tap.
- **Console.** See the printer's console and type commands, like in Mainsail or Fluidd.
- **System controls.** Restart Klipper, restart services, or reboot and shut down the printer's computer.
- **Watch the camera** full screen.
- **Share the board's camera.** On the 7B, and experimentally on the 5″, the screen's own camera can be a webcam in Mainsail or Fluidd. It stays off until you turn it on.
- **Fixed address.** Give the screen a fixed IP address under Settings → Network, if you'd rather not leave it to your router.
- **Multi-material.** AFC (Box Turtle) and Happy Hare: see which filament is in each lane and where the loaded one is.
- **Spoolman.** Browse your spools and filaments, and add or edit them right on the screen, with the same fields as Spoolman's website. Pick a filament from Spoolman's big list of brands instead of typing it all in. Weigh a spool to update what's left, and choose the printer's active spool.
- **Spool labels.** Print a label with the spool's QR code, name, colour and temperatures on a Bluetooth label printer. Scan it later to load that spool, for example with [afc-spool-scan](https://github.com/AFCProject/afc-spool-scan).
- **Scan a spool with the screen.** On boards with a camera (7B, and experimentally the 5″), open a printer, tap **Scan spool** and hold the spool's QR label to the camera. AFC and Happy Hare give the spool to the next lane you load; a printer without an MMU makes it the active spool.
- **Runs on a battery** too: plug an 18650 or LiPo into the board and the top bar shows its charge.
- **Looks the way you like.** Seven colour themes, each in light and dark, switched automatically at sunrise and sunset if you like, plus six accent colours. It also connects to Wi-Fi on first start, keeps the time, and works in landscape or portrait.

## Screenshots

![Home screen](docs/images/home.png)

| | |
|---|---|
| ![Printer status](docs/images/printer-status.png) | ![Move](docs/images/printer-move.png) |
| **Printer status**: progress, temperatures, quick controls | **Move**: jog and home the axes |
| ![Extrude](docs/images/printer-extrude.png) | ![Macros](docs/images/printer-macros.png) |
| **Extrude**: heat up and feed filament | **Macros**: your printer's macros as buttons |
| ![AFC](docs/images/mmu-afc.png) | ![Happy Hare](docs/images/mmu-happy-hare.png) |
| **Multi-material (AFC)** | **Multi-material (Happy Hare)** |
| ![Console](docs/images/printer-console.png) | ![System](docs/images/printer-system.png) |
| **Console**: the printer's console, send commands | **System**: restart services, reboot the host |
| ![Spoolman](docs/images/spoolman.png) | ![Settings](docs/images/settings.png) |
| **Spoolman** with a scannable spool QR code | **Settings** |
| ![Update button](docs/images/home-update.png) | ![Update dialog](docs/images/update-dialog.png) |
| A green **Update** button appears when a new version is out | See what's new, then install with one tap |

![Light mode](docs/images/home-light.png)

## Hardware

ESP32 Klipper Screen runs on Waveshare's ESP32-P4 all-in-one boards: a touchscreen with built-in Wi-Fi. No soldering or extra parts are needed, just a USB-C cable. Pick the size you like:

| Board | Screen | |
|---|---|---|
| **ESP32-P4-WIFI6-Touch-LCD-5** | 5″, 720 × 1280 | [Product page](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-5.htm). Has a [desk case](case/waveshare-5in/README.md). |
| **ESP32-P4-WIFI6-Touch-LCD-7** | 7″, 720 × 1280 | [Product page](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7-8-10.1.htm) |
| **ESP32-P4-WIFI6-Touch-LCD-7B** | 7″, 1024 × 600 | [Product page](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7b.htm). Has a [desk case](case/waveshare-7b/README.md). See the [7B guide](docs/WAVESHARE_7B.md). |
| **ESP32-P4-WIFI6-Touch-LCD-8** | 8″, 800 × 1280 | same page |
| **ESP32-P4-WIFI6-Touch-LCD-10.1** | 10.1″, 800 × 1280 | same page |

Each size has its own firmware. The installer asks which one you have, and updates keep to the right one.

- [Buy on Amazon](https://www.amazon.com/s?k=esp32+p4+5+inch&crid=1VNTQAY3AYSG2&sprefix=esp32+p4+5+inch%2Caps%2C187&ref=nb_sb_noss_1)

Your printers need **Klipper** with **Moonraker**, which comes with Mainsail, Fluidd and most Klipper setups.

**Building your own?** A DIY version with a separate ESP32-P4 board, a display and a small Wi-Fi chip is planned. A setup guide and installer for it will be added to the docs.

## Desk cases

![The desk case, exploded: front frame with the screen, body and screws](case/waveshare-5in/images/build-12-join-frame-to-body.png)

Both cases in the picture at the top are 3D-printable. They hold the screen at a 20° tilt, with a magnetic bezel and room inside for a battery. Every part prints without supports. Each comes with three backs to choose from: plain, a camera back for the board's own camera, or a back for an Arducam OV5647 5MP camera board. The [case overview](case/README.md) compares the cases and lists all the parts.

- **5″ case**: with buttons for POWER, BOOT and RESET on top. **[→ Build guide](case/waveshare-5in/README.md)**: print files, parts list and step-by-step assembly.
- **7B case**: same style, with openings in the sides for the USB ports, the power switch and the BOOT/RESET buttons. **[→ Build guide](case/waveshare-7b/README.md)**. It's new and not test-printed yet, so print the front frame first and check the fit.
- **7B case with a rear camera**, designed by [@IGLO70](https://github.com/IGLO70): a different case that folds the 7B's camera back to look out through the rear. **[→ Photos and print files](case/waveshare-7b-rear-camera-iglo70/Readme.md)** (in German, with an English summary).

## Getting started

1. Open the **[web installer](https://supercrossed.github.io/esp32-klipper-screen/)** in Chrome or Edge, plug in the display, and click **Install**.
2. On the display, pick your Wi-Fi network and enter the password.
3. Tap **Add printer**, then **Start search**, and add your printers.

That's it. Future updates install from the screen.

More detail is in the [install guide](docs/INSTALL.md).

**Interface language:** choose English or Deutsch under Settings → Display → Language.
See [language support](docs/LOCALIZATION.md).

## More information

- [Install guide](docs/INSTALL.md)
- [How to use it](docs/USAGE.md)
- [Printer setup tips](docs/MOONRAKER.md): webcams, Spoolman, multi-material
- [Troubleshooting](docs/TROUBLESHOOTING.md)
- [Desk cases](case/README.md): [5″ build guide](case/waveshare-5in/README.md), [7B build guide](case/waveshare-7b/README.md), parts list for all cases
- [Building it yourself](docs/BUILDING.md) and [how it works](docs/ARCHITECTURE.md)
- [What's new](CHANGELOG.md)

Found a bug or have an idea? [Open an issue](https://github.com/supercrossed/esp32-klipper-screen/issues).

## License

[MIT](LICENSE). Icons are from [Material Design Icons](https://pictogrammers.com/library/mdi/). See [third-party notices](THIRD_PARTY_NOTICES.md).
This is a community project and isn't affiliated with Klipper, Moonraker, Mainsail, Fluidd, Spoolman, AFC, Happy Hare or Waveshare.
