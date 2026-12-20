# Changelog

Format: [Keep a Changelog](https://keepachangelog.com/en/1.1.0/). This project uses [semantic versioning](https://semver.org/).

## [Unreleased]

## [0.7.2] - 2026-12-20

### Fixed
- **The screen could show "charging" while running on battery**, mostly with big batteries (3000 mAh and up) or a nearly full one. It now takes the battery size and brightness into account.
- **Changing light / dark / auto could restart the screen.** The same could happen when changing the colour or language.
- **Updates over Wi-Fi failed with "Unexpected reply from GitHub"** since v0.7.1. Screens on older versions can update again too.

### Changed
- The case print files in a release are now one zip per case: `case-5in-print-files.zip` and `case-7b-print-files.zip`.

## [0.7.1] - 2026-12-11

### Added
- **Camera backs for both desk cases.** The 5″ and 7B desk cases each have a second body with a camera port in the back, so the board's camera can look out behind the screen. It holds the camera with @IGLO70's printed carrier and clamp. The plain body is still there: print one or the other. See the [5″](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-5in/README.md#optional-camera-back) and [7B](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-7b/README.md#optional-camera-back) build guides.
- **Arducam camera backs.** A third body for both desk cases, for an Arducam OV5647 5MP camera board: four screw bosses inside the back wall and a round lens hole. It needs a 22-pin to 15-pin camera cable. Not test-printed yet. See the [5″](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-5in/README.md#optional-arducam-camera-back) and [7B](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-7b/README.md#optional-arducam-camera-back) build guides.
- **Panel camera on the 5″ (experimental).** The 5″ board has the same camera connection as the 7B, so Settings → **Panel camera** now appears on the 5″ too. Nobody has tested it with a camera yet, and the page says so. Feedback is welcome.
- A [case overview](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/README.md) that compares the three cases and lists all the parts for each.
- **Scan spool.** On boards with a camera, a printer's right bar has **Scan spool**: hold a spool's QR label to the camera and the spool goes to that printer. AFC and Happy Hare give it to the next lane you load (`SET_NEXT_SPOOL_ID` / `MMU_GATE_MAP NEXT_SPOOLID`); a printer without an MMU makes it the active spool. Nothing moves. Reads Spoolman's codes in upper or lower case and spool links; refuses filament labels. Not yet tested with a real camera: feedback welcome. ([#1](https://github.com/supercrossed/esp32-klipper-screen/issues/1))

### Changed
- The `case` folder is reorganised into one folder per case: `waveshare-5in`, `waveshare-7b` and `waveshare-7b-rear-camera-iglo70`. Each has its guide, print files, pictures and the board's dimensions.
- The 7B case guide is now a full step-by-step build guide with pictures, like the 5″ one.

### Fixed
- The 5″ board's dimensions page said 1024 × 600; it is 720 × 1280.

## [0.7.0] - 2026-12-10

### Added
- **A desk case for the 7B.** It's in the same style as the 5″ case: leaning back 20°, with a magnetic bezel, hidden screws and room for a battery. It has openings in the sides for the USB ports, the power switch and the BOOT/RESET buttons, extra room at the back for the display's screws, a battery and cables, and a cable notch. The print files are attached below. See the [7B case guide](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-7b/README.md). It hasn't been test-printed yet, so print the front frame first and check the fit.
- **A second 7B case, with a rear-facing camera**, designed by @IGLO70: the 7B's camera folds back to look out through the rear. Print files, the editable source and photos are in [the repo](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-7b-rear-camera-iglo70/Readme.md).
- **Share the 7B's camera with your printer.** On the 7B, Settings → **Panel camera** turns the screen's own camera into a webcam for Mainsail, Fluidd or Moonraker. Pick the picture size, frame rate, quality, rotation and mirroring. It's off until you turn it on, and while it's on, anyone on your network can view it. See the [7B guide](https://github.com/supercrossed/esp32-klipper-screen/blob/main/docs/WAVESHARE_7B.md#optional-onboard-camera). Thanks to @IGLO70.
- **Fixed IP address.** Settings → Network can now give the screen a fixed address, with subnet mask, gateway and DNS. Automatic (DHCP) is still the default. Thanks to @IGLO70.
- Board dimensions for the 5″ and 7B, for anyone designing their own case: [5″](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-5in/dimensions.md), [7B](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-7b/dimensions.md).

### Changed
- The diagnostic commands on the serial console also work over the board's native USB port.

## [0.6.0] - 2026-12-08

### Added
- **Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (1024 × 600).** New `7b-rev1` firmware for the 7B with an ESP32-P4 revision 1.x chip (hardware-tested on revision 1.3; revision 3.x is untested). Pick **7B** in the [web installer](https://supercrossed.github.io/esp32-klipper-screen/); the 7″ option is a different panel. Details in the [7B guide](docs/WAVESHARE_7B.md). Thanks to @IGLO70.
- **German interface.** Settings → Display → Language: English (default) or Deutsch, with a QWERTZ keyboard. Printer names, macros and Klipper values stay as they are. See [language support](docs/LOCALIZATION.md).
- **Printer light switch** on the Tune page for a configured `output_pin LED`.

### Changed
- When Klipper doesn't report layer numbers, the current layer is estimated from the Z height and the file's metadata, shown with `~`. Z-hop and variable layer heights can throw the estimate off.

## [0.5.1] - 2026-11-12

### Fixed
- **The web installer works on newer boards.** On boards with the newer ESP32-P4 chip (revision 3), the installer stopped with "Failed to initialize", and holding BOOT didn't help. It now uses ESP Web Tools 10.5.2, which recognises these chips. The firmware itself is unchanged.

## [0.5.0] - 2026-11-10

### Added
- **Add and edit in Spoolman, from the screen.** New **Spools / Filaments / Makers** tabs, a **New** button, and **Edit**, **Duplicate** and **Delete** on each item, with the same fields, units and help text as Spoolman's own web page:
  - **Filaments:** name, manufacturer (pick one or add a new one), single or multi-colour (with direction), material, price, density, diameter, weight, spool weight, temperatures, article number and comment.
  - **Spools:** filament, first / last used dates, price, initial and empty weight, used / remaining / measured weight (the other two are worked out as you type, as in Spoolman), location (pick or add), lot number, comment, and how many identical spools to create.
  - **Manufacturers:** name, empty spool weight and comment.
  - **Extra fields** you've defined in Spoolman's settings show up on the forms too.
- **Fill in a new filament from Spoolman's online filament database:** search by maker, name, material or colour (about 9,500 filaments) and tap one. A manufacturer that doesn't exist yet is created when you save, as Spoolman does.
- **Print spool and filament labels on a Bluetooth label printer** (tested with the Clabel CT221D and 50 × 30 mm labels). **Print label** prints the QR code with the name, material, maker, colour, nozzle and bed temperatures. Set it up in **Settings → Label printer**: search, tap your printer, test print, nudge the position, darkness. Bluetooth runs on the board's Wi-Fi chip and only while printing: the printer is released, and Bluetooth turned off, 30 seconds after the last label.
- **Weigh** a spool: type what the scale shows (spool included) and Spoolman works out what's left. **Archive / Unarchive** a spool, and an **Archived** button to show archived ones.
- **QR codes for filaments** (a link to the filament's page in Spoolman). A spool's code stays Spoolman's `web+spoolman:` code, which barcode scanners (AFC, Happy Hare) read; Settings → Label printer can make it a web link for phones, and tapping the code switches one spool. New spools and filaments show their code as soon as they're saved.
- Prices show your Spoolman currency (€, $, £, …).

### Changed
- **Smoother scrolling on the 5″** (about 7% more frames on full-screen scrolls, e.g. 18.5 → 19.9 fps). The screen is a portrait panel used sideways, so every frame is rotated by the P4's image hardware; that now happens in the background while the next part of the frame is drawn, instead of one after the other. Tested for hours, including 15 minutes of webcam, with the picture checked pixel for pixel against what the UI drew. The 7″, 8″ and 10.1″ keep the old way until they're tested.
- Typing into a number field (on the Spoolman forms and the temperature pad) replaces the number that's there instead of adding to it.
- Fields near the bottom of a page now scroll up above the on-screen keyboard.

### Fixed
- A dialog that was open when the page changed (for example after tapping a job-finished banner) is now closed, instead of acting on the page you'd left.

## [0.4.13] - 2026-11-09

### Added
- **7″, 8″ and 10.1″ screens.** The firmware now also runs on Waveshare's ESP32-P4-WIFI6-Touch-LCD-7 (720 × 1280), -8 and -10.1 (800 × 1280). Each size has its own firmware in every release. The [web installer](https://supercrossed.github.io/esp32-klipper-screen/) asks which screen you have, and the screen's own updater only ever installs the firmware for its size.
- Settings → Device shows which board the firmware is built for.
- **Colour themes.** Settings → Display → Colour theme: Slate (the look so far), Midnight, Forest, Ember, Ocean, Rose and Graphite (true black). Each has its own dark and light version and follows Dark / Light / Auto. A theme brings its own accent colour; pick a different accent on top if you like, or *Theme* to go back to the theme's own. Buttons, dropdowns and switches now follow the theme too.

### Changed
- **The home page opens faster:** about 130 ms instead of 170 ms when a printer has a job thumbnail. Each thumbnail is now decoded and shrunk once, and kept until the printer's job changes, instead of being decoded again every time.
- The **Print finished** and **Print cancelled** banners go away by themselves after 10 seconds. Failures and stops still stay until you dismiss them.
- Release file names now include the screen size (`5in`, `7in`, `8in`, `10in`), for example `esp32-klipper-screen-5in-v0.4.13.bin` and `bootloader-5in.bin`. The 5″ app file keeps its old name, so 5″ screens update as before.

### Fixed
- **Time left now matches Mainsail.** Progress counts only the G-code itself, not the slicer's thumbnails and settings stored in the same file, so it no longer lags behind. Time left is now the average of the file-progress and filament-used estimates, like Mainsail's default. Before, it could show about twice as long as Mainsail near the end of a print.

## [0.4.11] - 2026-11-08

### Changed
- **Smoother, faster screens.** Text now draws about 2.5 times faster, so lists scroll much more smoothly, and the screen keeps more memory free for Wi-Fi. The font looks the same.
- **Smoother webcam.** The camera now plays its live video stream instead of fetching one picture at a time, and the screen downloads the next frame while it shows the current one. A 1080p camera went from under 2 to about 3–6 frames per second; 720p cameras are smoother still. Cameras without a stream still work as before.
- **More realistic battery %.** The Li-ion curve is now the average of four real, slow discharges of common cells (LG HG2, Panasonic NCR18650PF, Samsung 20R and 30T, from university test data), measured at the low current this board draws. Before, 3.6 V on battery showed under 20%; now it shows about 40%. 0% is now the **Turn off when empty** voltage you set, so the number reaches 0 right when the screen turns itself off.
- **History and Files show the 5 most recent** jobs and files. Files says how many there are in total.
- **Button labels in the top bar.** ⏻, BOOT and RST sit right under the board's POWER, BOOT and RESET buttons (landscape), so you know which is which in the case.
- Settings → Time no longer shows the note about time servers.

### Fixed
- The History tab no longer rebuilds itself every 15 seconds, which made scrolling stall for seconds at a time.

## [0.4.10] - 2026-11-08

### Added
- **Battery support** for a single Li-ion or LiPo cell (such as a protected 18650) in the board's BAT connector.
  - A battery icon in the top bar shows the charge in %. It's green above 50%, yellow down to 21% and red below that, with a lightning bolt while charging. It only appears while a battery is connected.
  - **Settings → Device → Battery** shows the status, charge, voltage and, on battery, roughly how long is left. Set your battery type (Li-ion 18650 or LiPo) and size there. The % is estimated from the voltage, so it only goes up while charging and only goes down on battery to keep it steady.
  - **Turn off when empty** (default: below 3.3 V, adjustable from 3.0 to 3.5 V) protects the cell, because the board has no protection chip of its own. You get a warning at 15%. Plug in USB to start the screen again.
- Note: the board always charges to 4.2 V; a lower charge limit isn't possible with its charger. Unplugging USB restarts the screen for a moment, which is how the board switches power. On battery, hold the POWER button to turn the screen off or on.
- **Desk case:** updated print files and renders, and a close-up of the buttons in the build guide.

## [0.4.9] - 2026-11-07

### Changed
- **Easier to read from a distance.** The whole screen now uses the Inter font, which is clearer at every size, and the important text is bold.
- **Bigger printer tiles on the home screen.** With up to four printers there are two columns, and the tiles share the full screen height, so names, file names, progress and temperatures are much larger. With one or two printers the tiles are extra large. Five or more printers use three columns.
- The heating target now shows next to (or under) each temperature, for example **220° /220°**.
- **Add printer** moved to a button at the bottom of the home screen, next to Spoolman. While there are no printers yet it's still a big tile.

### Fixed
- The screen could restart when it sent a lot of data at once over Wi-Fi. Outgoing Wi-Fi data now uses the large external memory too, like incoming data since 0.4.5.

## [0.4.8] - 2026-11-07

### Fixed
- **Checking for updates no longer fails with "Couldn't reach GitHub"** after the screen has been on for a while. The update check now uses much less of the screen's small internal memory.
- If memory is still tight when you tap **Update now**, the screen restarts first and then installs the update by itself straight after the restart. The progress bar shows up on its own.

If your screen shows "Couldn't reach GitHub", restart it (Settings → Device → Restart), then check for updates within a few minutes to install this version.

## [0.4.7] - 2026-11-07

### Added
- **Desk case.** A 3D-printable desk case holds the screen at a 20° tilt, with a magnetic bezel, buttons for POWER, BOOT and RESET, and room for a battery. Every part prints without supports. The print files (`.3mf`) and the full assembly (`.step`) are attached to this release, and the [build guide](https://github.com/supercrossed/esp32-klipper-screen/blob/main/case/waveshare-5in/README.md) walks through printing and assembly.

The screen's firmware is unchanged in this release.

## [0.4.6] - 2026-11-07

### Added
- **3D bed mesh view.** The Mesh tab now shows the bed in 3D, like Mainsail's heightmap: a coloured surface on the bed with the probe points marked, and the height exaggerated so small differences are easy to see. Drag to turn and tilt it, tap a point to read its exact height, and use **Reset view** to go back. **Top** shows the flat grid with values. Both have a colour scale with the lowest and highest point.

## [0.4.5] - 2026-11-07

### Fixed
- Wi-Fi is reliable again. Printers connect, scanning for printers no longer restarts the screen, and the update check reaches GitHub again.
- The Console tab, the webcam and online updates no longer crash the screen. Wi-Fi data now goes through the board's large external memory, so a burst of data or many connections at once can't run the small internal memory out.

Note: 0.4.3 and 0.4.4 had connection problems and are marked as pre-releases. If your screen is on 0.4.3, its updater may not reach GitHub; install 0.4.5 over USB with the web installer (your settings are kept).

## [0.4.4] - 2026-11-07 (pre-release, replaced by 0.4.5)

### Fixed
- Wi-Fi is reliable again. 0.4.3's crash fix made the connection drop data, so updates, the time sync and some printer requests could fail. The crash fix now works a different way: incoming Wi-Fi data goes into the large external memory instead of the small internal one.
- This also fixes online updates from 0.4.0, which crashed as soon as the download started.

## [0.4.3] - 2026-11-07

### Fixed
- The screen no longer restarts when you open the Console tab or the webcam. A burst of incoming data could run the Wi-Fi link out of memory.
- Long names no longer run under buttons or off the edge in the Wi-Fi list, the found-printers list, Settings → Printers and Spoolman. They now end in "..." instead.
- If the screen ever stops responding, it now restarts by itself after 20 seconds instead of staying frozen.

## [0.4.2] - 2026-11-07

### Fixed
- Alert sounds and the test sound now play. The speaker setup was redone to match the board maker's own working example.

### Changed
- Alert and sound settings moved from Settings → Display to **Settings → Device**.
- Keyboard works like a phone: tap the arrow key for one capital letter, double-tap it for caps lock, tap again to turn it off.

## [0.4.1] - 2026-11-07

### Fixed
- Files: the file name no longer overlaps the date and size underneath it.
- History: same fix for the job list.

## [0.4.0] - 2026-11-07

### Added
- **Tune** (left menu): adjust the Z offset (babystep) during a print, plus speed, flow and part-fan sliders.
- **Files** (left menu): browse the printer's files, newest first, with the picture, print time and filament, and start a print.
- **Print alerts.** When any printer finishes, fails or is cancelled, a banner pops up with an *Open* button, and the display plays a chime. You can turn it off or change the volume in Settings → Display.
- **History** (right menu): recent jobs and lifetime totals.
- **Mesh** (right menu): a colour map of the bed mesh, saved profiles to load, and Calibrate / Clear.
- **Camera picker** when a printer has more than one camera.
- **Auto theme:** switches to light at sunrise and dark at sunset where you are. Choose Dark, Light or Auto in Settings → Display.
- **Accent colours:** Blue, Orange, Green, Purple, Pink or Teal, each tuned for both light and dark mode.

### Changed
- Automatic time zone now also remembers your rough location, used only for sunrise and sunset.

## [0.3.0] - 2026-11-07

### Added
- **Console.** See the printer's Klipper console and send commands, just like in Mainsail or Fluidd. Shortcut buttons for common commands.
- **System controls.** Restart Klipper or the printer's firmware, restart, stop or start services (Klipper, Moonraker, Crowsnest, KlipperScreen and so on), and reboot or shut down the printer's computer. Every risky action asks first.
- A **second menu on the right** of each printer page, for Camera, Spools, Console and System. More features will appear here.

### Changed
- Emergency stop and quick controls are now at the top of the Status page, so they're always visible.
- Moving and extruding no longer leave the printer in relative mode afterwards.
- Fewer pop-up messages: moving, extruding and setting temperatures only show a message if something goes wrong. Messages now say which printer they're about.
- If an update fails, you can try again straight away.

### Fixed
- Long macro names could be cut off and fail to run.
- Status page text could overlap on smaller layouts.
- Console messages with special characters showed empty boxes.
- An empty temperature entry no longer turns the heater off.
- Opening the camera right after closing it could fail.
- Status labels are readable on every status colour.

## [0.2.0] - 2026-11-07

### Added
- **Built-in updates.** The display checks for new versions by itself. When one is out, a green **Update** button appears at the top of the screen. Tap it to read what's new and install. You can also check by hand in Settings → Updates.
- If an update ever fails to start properly, the display goes back to the previous version on its own.
- Updates tile in Settings with the installed and latest version.

### Changed
- Printer tiles on the home screen have a cleaner, consistent layout: same spacing on every tile, temperatures in three even columns, and small matching icons for MMU, Spoolman and camera.
- Chamber heaters and chamber sensors now have different names.
- Tidier filament-path graphic on the MMU page.

### Upgrading from 0.1.0
Version 0.1.0 can't update itself. Install 0.2.0 once with the [web installer](https://supercrossed.github.io/esp32-klipper-screen/) (leave *Erase device* unticked to keep your printers and Wi-Fi). Every later version installs from the screen.

## [0.1.0] - 2026-11-07

First public release.

### Added
- Multi-printer home screen. Tiles show nickname (long-press to rename), status, progress, ETA, temperatures, thumbnail, and MMU/Spoolman/webcam badges.
- Printer page with a sidebar:
  - **Status**: job, temperatures with tap-to-set, pause/resume/cancel, home, motors off, heaters off, emergency stop.
  - **Move**: XY/Z jog, homing, QGL or Z-tilt.
  - **Extrude**: preheat presets, extrude/retract with length and speed, load/unload filament macros.
  - **MMU**: AFC and Happy Hare lanes, plus a filament-path graphic.
  - **Macros**.
  - **Spools**: Spoolman spools and filaments, a QR code per spool, set or clear the active spool.
  - **Camera**: fullscreen webcam on the hardware JPEG decoder and PPA.
- Printer discovery (mDNS plus subnet scan) and manual add with an IP numpad.
- First-boot Wi-Fi setup through the onboard ESP32-C6, NTP time with automatic time zone.
- Settings grid: Network, Printers, Display (light/dark mode, brightness, rotation), Time, Device.
- Material Design Icons throughout.
- USB serial console for headless setup and debugging.
- Web installer (GitHub Pages) and CI release builds.

[0.4.13]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.13
[0.4.11]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.11
[0.4.10]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.10
[0.4.9]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.9
[0.4.8]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.8
[0.4.7]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.7
[0.4.6]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.6
[0.4.5]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.5
[0.4.4]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.4
[0.4.3]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.3
[0.4.2]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.2
[0.4.1]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.1
[0.4.0]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.4.0
[0.3.0]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.3.0
[0.2.0]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.2.0
[0.1.0]: https://github.com/supercrossed/esp32-klipper-screen/releases/tag/v0.1.0
