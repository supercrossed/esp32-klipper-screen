# Gehäuse für das Waveshare ESP32-P4-WIFI6-Touch-LCD-7B

SolidCraft-Konstruktion für das **7B-Display mit 1024 × 600 Pixeln**. Zum Gehäuse
gehören Front- und Rückschale, Kameraträger, Kameraklemme und ein Armadapter als
Anschluss für eine eigene Halterung. Die Befestigung am Drucker oder Druckergehäuse
kann daran nach Bedarf weiterkonstruiert werden.

Das Gehäuse ist bereits montiert. Die Originalkamera ist nach hinten umgeklappt
und schaut durch die Rückseite auf den Drucker. Der Benutzer hat am 09.12.2026
bestätigt, dass Kamera und Bedienung sowohl am Display als auch im Klipper-Dashboard
funktionieren. Getestet wurde ein ESP32-P4 mit **Chiprevision 1.3**; das ist keine
Angabe zur Leiterplattenrevision. Andere Chiprevisionen wurden nicht geprüft.

Dieses Gehäuse ist für das 7B konstruiert. Die ursprüngliche 5-Zoll-Konstruktion
im übergeordneten `case`-Ordner ist ein anderes Gehäuse.

## Fotos des gedruckten Gehäuses

Fotos des montierten Gehäuses vom 09.12.2026. Zu sehen sind die Vorder- und
Rückseite, seitliche Aussparungen und die aktivierte Originalkamera.

| Vorderansicht mit Druckerstatus | Vorderansicht mit Druckerübersicht |
|---|---|
| ![Montiertes 7B-Gehäuse mit Statusseite](pictures/20261209_145745.jpg) | ![Vorderseite mit Druckerübersicht](pictures/20261209_145723.jpg) |
| **Rückseite mit Kameraaufnahme und Lüftungsöffnungen** | **Rückschale und Kamerahalterung in Schrägansicht** |
| ![Rückseite mit Originalkamera](pictures/20261209_145805.jpg) | ![Schrägansicht der Rückschale](pictures/20261209_145833.jpg) |
| **Schräge Vorderansicht und seitliche Aussparungen** | **Aktivierte Kamera: 800 × 640, 85 %, 180°** |
| ![Schrägansicht des Gehäuses](pictures/20261209_145909.jpg) | ![Kamera-Einstellungen am montierten Display](pictures/20261209_150121.jpg) |

Die Fotos ergänzen die CAD-Vorschau. / Photos show the assembled enclosure and
its camera settings; the CAD preview below shows the source design.

![CAD-Vorschau der Gehäuserückseite](preview.png)

## Dateien

| Datei | Inhalt |
|---|---|
| [Displaygehaeuse_V1_Probemontage.sc](Displaygehaeuse_V1_Probemontage.sc) | Bearbeitbare SolidCraft-Quelldatei; der ursprüngliche Dateiname ist erhalten |
| [AV_Frontschale-petgV2.3mf](AV_Frontschale-petgV2.3mf) | Frontschale |
| [AV_Rueckschale-petgV2.3mf](AV_Rueckschale-petgV2.3mf) | Rückschale |
| [AV_Kameratraeger-petgV2.3mf](AV_Kameratraeger-petgV2.3mf) | Kameraträger für die nach hinten gerichtete Originalkamera |
| [AV_Kameraklemme-petgV2.3mf](AV_Kameraklemme-petgV2.3mf) | Kameraklemme |
| [AV_Armadapter-petgV2.3mf](AV_Armadapter-petgV2.3mf) | Anschlussblock für eine eigene Halterung |

Die 3MF-Dateien sind Cura-Projekte mit Profilen für den Anycubic Vyper und PETG.
Bei einem anderen Drucker die Einstellungen im Slicer anpassen. Aus den Dateinamen
allein lassen sich keine allgemein passenden Druckparameter ableiten.

Für die GitHub-Kopien wurden lokale Cura-SettingsGuide-Hilfebildpfade entfernt.
Die Modellgeometrie und die übrigen Archivdateien, einschließlich der Druckprofile,
sind unverändert. Die lokalen Originaldateien bleiben erhalten.

## Kamera und Montage

Die Kamera bleibt über ihr kurzes Flachbandkabel am Display angeschlossen. Sie wird
nach hinten umgeklappt und mit Kameraträger und Kameraklemme gehalten. Beim Montieren
das Kabel nicht einklemmen und die Zugänglichkeit von USB, SD-Karte und Bedienelementen
prüfen. Die konkrete Halterung, ihr Winkel und die Befestigung am Drucker müssen zum
eigenen Aufbau passen; der Armadapter ist der Ausgangspunkt dafür.

Durch das Umklappen steht das Kamerabild auf dem Kopf. In der Firmware unter
**Einstellungen → Display-Kamera** folgende Werte wählen und **übernehmen**:

- Display-Kamera aktivieren.
- Bilddrehung **180°**, horizontale Spiegelung **aus**.
- Für den Einstieg 400 × 320 Pixel, maximal 5 fps und JPEG-Qualität 70 %.
- Im montierten Aufbau wurden auch **800 × 640 Pixel, maximal 5 fps und 85 %**
  verwendet; der Benutzer bestätigt den Betrieb am Display und im Dashboard.

Die Kameradrehung verändert nicht die Ausrichtung von Bildschirm oder Touch.
Im Dashboard die Drehung auf **0°** lassen, wenn das Panel das Bild bereits dreht.
Sonst würde dieselbe Korrektur zweimal angewendet.

## Einbindung in Moonraker / Mainsail / Fluidd

Die Kamera ist eine abschaltbare Option der 7B-Firmware und ab Werk deaktiviert.
Nach dem Aktivieren zeigt die Einstellungsseite die aktuellen Adressen:

- Einzelbild: `http://<Panel-IP>:8081/snapshot.jpg`
- MJPEG-Stream: `http://<Panel-IP>:8082/stream`

Im Dashboard eine zusätzliche Webcam mit dem Dienst **MJPEG-Streamer** anlegen,
beide Adressen eintragen und das Seitenverhältnis **5:4** verwenden. Die vorhandene
Druckerkamera kann daneben bestehen bleiben. Live-Video benötigt keine SD-Karte;
es werden keine Aufnahmen gespeichert.

Für eine gleichbleibende Adresse entweder eine DHCP-Reservierung im Router oder
unter **Einstellungen → Netzwerk** eine passende feste IPv4-Adresse mit Maske,
Gateway und DNS einstellen. Standard bleibt DHCP.

Weitere Einrichtung, Diagnose und Grenzen: [7B-Firmwarebeschreibung](../../docs/WAVESHARE_7B.md).

## English summary

This is a separate SolidCraft enclosure for the 1024 × 600 Waveshare 7B, with five
Cura/3MF print projects and an adapter for a custom support arm. The original OV5647
camera folds backwards through the rear shell. Set **180° rotation in the panel**
and keep dashboard rotation at 0°. The owner has assembled it and confirmed camera
operation on both the display and the printer dashboard on ESP32-P4 chip revision
1.3. The included Vyper/PETG slicer profiles need adapting for other printers.
