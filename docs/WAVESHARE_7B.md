# Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (ESP32-P4 rev 1.x)

The `lcd7b` build is for the **7B with a 1024 × 600 landscape panel**.
The existing `lcd7` build uses a different 720 × 1280 portrait panel.

Buy it from [Waveshare](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7b.htm). For a printed case, see the
[7B desk case](../case/waveshare-7b/README.md) or [@IGLO70's 7B case with a rear-facing camera](../case/waveshare-7b-rear-camera-iglo70/Readme.md).

## Tested hardware

| Item | Tested configuration |
|---|---|
| Board | Waveshare ESP32-P4-WIFI6-Touch-LCD-7B |
| ESP32-P4 chip revision | **1.3, read directly with esptool** |
| Display / touch | 1024 × 600 EK79007 MIPI-DSI / GT911 |
| Flash / PSRAM | 32 MB / 32 MB, PSRAM at 200 MHz |
| Wi-Fi | Factory ESP32-C6 firmware over 4-bit SDIO |
| Toolchain | ESP-IDF 5.5.5 |

The owner confirmed smooth touch and operation, correct touch alignment,
readable German text and a working German keyboard on 7 December 2026.
The revision above identifies the ESP32-P4 silicon; no PCB revision was inferred.

This profile selects **ESP32-P4 revisions before 3.0**, with minimum 1.0 and
maximum 1.99. Rev. 3.x uses a different silicon configuration and **has not been
hardware-tested here**. Check the chip revision before building or flashing.
Do not use the existing `7in` firmware or web-installer selection for the 7B.

## Build and flash

Activate ESP-IDF 5.5.5 or 5.5.6, then use a separate build directory:

```sh
idf.py -B build_lcd7b -DBOARD=lcd7b build
idf.py -B build_lcd7b -DBOARD=lcd7b merge-bin -o merged.bin
idf.py -B build_lcd7b -DBOARD=lcd7b -p <PORT> flash monitor
```

The merged image is `build_lcd7b/merged.bin`, flashed at offset 0x0.
Normal `idf.py flash` writes individual firmware partitions and preserves NVS.
The dedicated OTA asset is `esp32-klipper-screen-7b-rev1-app.bin`.
The existing partition layout with two 6-MB app slots remains valid on 32-MB flash.

Set up Wi-Fi and add your own Moonraker host in the interface. Use port 7125
for direct Moonraker access, or port 80 when an HTTP reverse proxy serves it.
No printer address, credentials or printer-specific bootstrap is included.
Choose English or German under Settings → Display → Language.

## Board differences

- BSP `waveshare/esp32_p4_wifi6_touch_lcd_7b` is pinned to 3.0.1, compatible
  with the project's modified LVGL adapter 0.6.4 and LVGL 9.5.0. BSP 3.0.2
  requires adapter >=0.8.
- Native landscape geometry, RGB565 and three framebuffers. The normal
  landscape mounting uses the manufacturer's 180-degree display rotation.
- The tested GT911 needs an additional native 180-degree axis correction.
  This is composed with display rotation before the optional axis swap;
  normal landscape uses swap=0, mirror_x=0, mirror_y=0.
- Backlight is GPIO32, initialized by `bsp_display_new()`; it is not initialized
  a second time by the application.
- SDIO: CLK18, CMD19, D0–D3 on GPIO14–17, C6 reset on GPIO54.
- The original board family's GPIO20/GPIO26 battery assumptions do not apply.
  Battery polling, power-off checks and battery controls are disabled on 7B.
- Partial draw-buffer allocation honors `profile.use_psram`. A 1024 × 240
  RGB565 buffer cannot fit in internal SRAM; it now uses the requested PSRAM
  without falling back to the generic allocation path.

## Validation and limits

The complete local build, image creation and flashing passed; esptool verified
written data hashes. Boot confirmed PSRAM memory-test success, panel geometry,
GT911 detection and the C6 link. Moonraker status polling showed a completed
print at 100%, two heaters and a camera. No printer commands were executed
as part of those initial automated checks.

English/German switching and language persistence across reboots passed on the
board. Screenshots of Home, Display settings and printer status were inspected;
German captions wrap within narrow controls. Translation and keyboard checks
are documented in [LOCALIZATION.md](LOCALIZATION.md).

Touch/display coordinate round trips were checked mathematically for all four
orientations. Physical touch validation was performed in normal landscape only.
On the Wi-Fi page, `fbcheck` reported 1,612 differing pixels out of 614,400
(0.26%); its cause was not established. The existing project documents snapshot
differences on live pages. This is not claimed as a pixel-exact framebuffer pass.
The other boards were not hardware-tested in this change.

References: [Waveshare examples](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-7B),
[BSP 3.0.1](https://components.espressif.com/components/waveshare/esp32_p4_wifi6_touch_lcd_7b/versions/3.0.1).

## Layer fallback and printer lighting

Klipper's explicit `print_stats.info` layer counters take priority. For files
without those counters, the status page estimates the current layer while
printing from G-code Z and Moonraker's `first_layer_height` / `layer_height`
metadata. A `~` marks the estimate. It excludes bed compensation and babystepping;
Z-hop and variable layer heights can affect accuracy. Pausing retains the last
known layer, and missing metadata leaves the layer unknown. The total comes from
Klipper or the file's `layer_count` metadata.

Tune now has a lighting switch for a configurable `output_pin LED`. The display
polls its actual state and sends `SET_PIN` asynchronously, honoring PWM `scale`.
The control is disabled offline or when its state is unknown. Unrelated output
pins, including probe reset and beeper outputs, are not offered as lighting.
Other output names and `led` / `neopixel` devices are outside this control's scope.

On 8 December 2026, the layer fallback and switch were checked on the same
revision-1.3 panel during an active print. The screen showed successive estimates
of 8/57 and 9/57, matching G-code Z and the file metadata. Touch input toggled the
LED output from 0 to 1 and back to 0; Moonraker confirmed both changes, the original
state was restored and the print continued. This verifies command/state handling,
not a physical observation of the lamp. The Status, Tune and Extrude pages were
inspected in German at 1024 x 600. Only lighting commands were sent during these
additional checks; no motion, heater or print-control commands were tested.

## Optional onboard camera

The 7B's original OV5647 can serve JPEG snapshots and MJPEG for Moonraker,
Mainsail or Fluidd. **Settings > Panel camera** offers activation, 400 × 320 or
800 × 640 output, a maximum of 1/2/5/10 fps, JPEG quality 50/70/85%, 0/180°
rotation and horizontal mirroring. Press **Apply camera settings** to save and
restart capture asynchronously. Defaults are disabled, 400 × 320, 5 fps, 70%
quality, 0° and no mirroring. Settings persist in NVS. A missing camera produces
an error message without intentionally stopping printer control.

Capture uses the BSP's existing I2C bus and MIPI supply without resetting touch
or display. `esp_video` 2.3.0 is included only for `lcd7b` and `lcd5`; the ISP handles automatic
exposure and white balance. The 5″ board has the same camera bus and supply, so its
firmware includes the camera too, but it is untested there and the settings page marks
it as experimental. The hardware JPEG input is RGB565, compatible with
ESP32-P4 revision 1.3. The frame-rate setting limits encoded output, not the sensor
clock. Bounded buffers live in PSRAM: **live video needs no SD card and records
nothing to it**. Disabling the camera stops capture and both camera HTTP servers.

The settings page shows the current addresses:

- Snapshot: `http://<panel-ip>:8081/snapshot.jpg`
- MJPEG: `http://<panel-ip>:8082/stream`
- Read-only diagnostics: `http://<panel-ip>:8081/status`

Add a separate webcam in the printer dashboard using service **MJPEG-Streamer /
`mjpegstreamer`**, these two image URLs, a matching target frame rate and aspect
ratio **5:4**. Existing printer cameras can remain configured. Moonraker stores
the webcam entry; the panel supplies the video. See the
[Moonraker webcam API](https://moonraker.readthedocs.io/en/latest/external_api/webcams/).
Two concurrent MJPEG viewers plus independent snapshots are supported. Images
are available without authentication on the reachable local network while enabled.
HTTPS dashboards may require an HTTP reverse proxy to avoid mixed-content blocking.

Both desk cases ([7B](../case/waveshare-7b/README.md#optional-camera-back),
[5″](../case/waveshare-5in/README.md#optional-camera-back)) have an optional camera back
that uses @IGLO70's camera carrier. The [separate 7B enclosure](../case/waveshare-7b-rear-camera-iglo70/Readme.md) folds the
camera backwards through its rear shell. Use **180° rotation in the panel** for
this mounting; leave dashboard rotation at 0° to avoid applying it twice.
Camera rotation does not alter display or touch orientation.

## Optional fixed IPv4

**Settings > Network** adds fixed IPv4 address, subnet mask, gateway and DNS fields.
DHCP remains the default. Choose a free address, enable fixed IPv4 and press
**Apply network settings** to validate, save and reconnect. Disabling the switch
and applying restores DHCP. Invalid addresses, non-contiguous masks, network or
broadcast host addresses, and gateways outside the subnet are rejected. Invalid
saved static tuples fall back to DHCP. A router DHCP reservation also provides a
stable camera address. Update dashboard camera URLs if the panel address changes.

## Camera and enclosure validation on 9 December 2026

The sensor reported OV5647 PID `0x5647` on the same ESP32-P4 chip-revision-1.3
panel. The owner has installed it in the enclosure, folded backwards, and confirms
that it works on both the display and the printer dashboard. Their tested settings
are **800 × 640, maximum 5 fps, quality 85%, 180° and no mirroring**. Generic
firmware defaults remain unchanged as described above.

Both output sizes passed read-only checks with two concurrent MJPEG clients and
independent snapshots. Measured output was about 4.4–4.6 fps at the 5-fps limit.
Real JPEGs confirmed 180° rotation; three on/off cycles returned identical free
heap values. Applying OFF through the UI also ended an active stream and closed
both ports. Restart preserved camera and network settings. Twelve IPv4 validation
cases passed on hardware; static IPv4 and returning to DHCP were checked using
the panel's existing leased address. Moonraker confirmed snapshot reachability.
The panel's own preview also ran alongside an external viewer. No printer motion,
heater or print-control commands were sent during camera testing.

The sanitized public 7B source builds with ESP-IDF 5.5.5. Translation/keyboard
checks pass with 705 entries. Other board profiles were not hardware-tested.

## Camera diagnostics

UART0 and native USB both accept console input. `camera` reports status;
`camera on|off`, `camera size 0|1`, `camera fps 1..10`, `camera quality 30..90`,
`camera rotate 0|180` and `camera mirror 0|1` save and apply settings.
`ipcfg` reports addressing; `ipcfg dhcp` or
`ipcfg static <ip> <mask> <gateway> <dns>` applies a mode. `netcheck` with those
four address arguments validates only. These addressing commands reconnect Wi-Fi.

`python tools/test_panel_camera.py <panel-ip>` checks two MJPEG streams, independent
snapshots, JPEG dimensions and frame counters without changing settings. For the
larger size add `--width 800 --height 640`. After boot, wait for Wi-Fi and the first
printer poll before checking dashboard URLs or discovered webcams.
