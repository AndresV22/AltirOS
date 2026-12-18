# History of AltirOS

**English** | [Español](CHANGELOG.es.md)

Each section describes the functions and limits of that version. To install the current version, see the [installation guide](README.md#installation). Planned features are listed in the [road map](AltirOS-Hoja-de-ruta-y-plugins.md).

## 0.9.10-alpha.3 · Vasos 1.1.0

- Apps and faces share a counter, daily goal and reset preference. Studio supports linked faces, dynamic text, conditional images and progress bars.
- Update the firmware with Huge APP and full erase disabled. Install Vasos over the previous version to keep the count and add hidratacion.
- Local tests cover the VM, SDK, simulator, package update and day rollover. Physical validation is pending.

## 0.9.10-alpha.2 · AltirOS Studio

- Create Berry apps, drag elements, edit code and simulate buttons. Import or export an app with up to 3 watch faces. The simulator interprets the supported subset in JavaScript.
- Modular simulator sources generate a single offline HTML file. Open the updated file to use the editor. Packages use the 0.9.10-alpha.1 runtime. Select Huge APP and disable full flash erase when updating the watch.
- Vasos was tested on a physical watch with alpha.1. Local alpha.2 checks cover the build, buttons, SDK export and package validation. Physical testing of the combined package is pending.

## 0.9.10-alpha.1 · Berry

- The SDK packages a restricted Berry script with declared data permissions. The watch validates the script before execution and publishes the frame only after success.
- Vasos demonstrates keys, language, battery and saved state. Existing packages remain supported. Keep Huge APP and disable full flash erase when updating.
- Local VM and storage tests only. Physical Watchy testing is pending. Custom scripts require the watch until the simulator supports them.

## 0.9.9 · English and Spanish

- The steps widget reserves five digits and displays up to 99999. Studio previews that value. The recorded count is unchanged.
- Studio previews the battery at 100% so you can position the full value.
- Settings → Power lets you restart or power off after confirmation. Hold Back + Up + Down for 3 seconds to open the menu. OK wakes the watch from deep sleep. Alarms are suspended while the watch is off.
- The watch saves and checks the language before refreshing the display. The button test clears each highlight when you release the button.
- Studio, the simulator and the watch right-align variable values and bilingual labels. The SDK accepts single-language labels. Installed packages remain compatible.
- To update, keep Huge APP and leave full flash erase disabled. Compilation and local tests passed. These changes still need testing on a physical watch.

- English is the initial language of the watch and HTML. Settings → Language changes the watch and its WiFi panel. The simulator and Studio share an independent local preference.
- Day and month names and automatic date formats follow the selected language. Explicit Studio formats remain unchanged.
- Studio and the SDK support bilingual labels in new packages. Brisa 1.1.0 includes the brisa face and ritmo app. Contador, Panel and Principal also reached 1.1.0. Existing custom text remains unchanged.
- Dúo, Estado, Horizonte, Medianoche and Pulso moved to the compatibility test suite. The upgrade preserves existing installations.
- To upgrade, use Huge APP with full flash erase disabled. To switch to Spanish, hold OK from the face, press ↑ once and confirm Language.
- Compiling for Watchy v2.0 and local testing of both languages, recovery, packages, Studio and simulated preferences. Physical validation of restart, mobile panel, sleep and battery life pending.

- Corrected the Emperor reading and shortened the High Priestess title to keep the standard text size. Added tests for all 22 Tarot readings, dynamic plugin labels and the bounds of bundled declarative text.

- Validated RTC readings and pet states. Prevented stale forecasts across location changes and fixed SDK IDs, localized distance and simulator timers. Partitions are unchanged. Physical verification is pending. [Code review](INFORME-REVISION-0.9.9.md)

## 0.9.8-beta.3 · Installation and compatibility

- The plugin panel checks the format, installed version and integrity of declarative packages before sending them. The watch maintains final validation and verifies the official modules by SHA-256.
- Configuration and plugin writes require the origin of the local panel. The reader distinguishes declarative components from official modules and checks their limits before displaying them.
- The CRC-32 calculation processes four bits per step. File formatting and partitions are maintained. Comments on the project and internal documentation of the functions are in English. The interface is still in Spanish.
- To update, load the sketch with Huge APP and full flash erase disabled. Reload the mobile panel. Packages installed in beta 2 remain compatible.
- Local tests of 17 files and their altered copies, portal, recovery, hourly chime, simulator and Berry. Physical validation with the phone and battery life measurement are pending.

## 0.9.8-beta.2 · Migration of official packages

- Cumbre uses V3 declarative with an editable internal clock face. Mascota, Astro, 18 SEP and Tarot use a subtype V3 of official modules verified by SHA-256. They keep their RV32 programs and resources.
- The five factory packages move to version 2.0.0. When upgrading AltirOS, the manager migrates the old packages installed and retains its slot, activation, selected watch face and tone reversal. Respect the uninstalls and use the existing transactional index.
- Both the SDK and the portal and simulator recognize the official subtype. The previous packages are still accepted by the firmware. To update use Huge APP and disable full flash erase.
- The beta 2 review protects approved fingerprints during module generation. The simulator respects the modifications of Cumbre during migration. The web panel identifies Cumbre as a watch face and hides the application counter in packages without applications.
- Local tests for storage, recovery, migration and validation of 17 packages. The retry was checked after writing failures and lack of space, and the preservation of a modified Cumbre. Pending check on the physical watch the migration of each module, its data and its battery life.

## 0.9.8-beta.1.1 · Studio Configurable Elements

- Studio requires an identifier for new watch faces and supports circular cropping of images with adjustable zoom and position.
- Studio allows you to resize items from all four corners, with undoing and compatible scales.
- Studio creates analog, digital or mixed watch faces. Includes a configurable dial and example [Órbita](Plugins/Orbita.altiro).

- Add alignment guides, dates and test hours, circles, lunar phase per hemisphere, 14 icons, eight sources of progress and more date and time formats. Includes the watch face [Selene](Plugins/Selene.altiro).
- The watch directly calculates the remaining minutes, the percentage of the day and the status panel indicators. The three layers can be combined. The maximum per component passes to 96 layers and 240,000 pixels of accumulated drawing. The size remains limited to 8 KiB.
- Update firmware before loading new watch faces. Use Huge APP and keep the full flash erase off. Previous files are still supported.
- Compilation for Watchy v2.0 and local testing of SDK, simulator, validation and storage. The hardware test of this update is pending.

## 0.9.8-beta.1 · AltirOS Studio

- Studio identifies the Berry layers in the list and selector, indicates which one is in use and avoids adding a second one. Validation notices distinguish time and size problems.
- The simulator incorporates a layered watch faces editor with monochrome preview, photos, Pixel or LCD font for the time, V1 import and V3 watch faces extraction. Exports independent V1 files.
- The firmware, simulator and SDK incorporate four independent status icons. To use them update with Huge APP and full flash erase disabled. Existing packages are preserved.
- Brisa and Ritmo were tested in Watchy during alpha 3. In this beta, package compilation, local drawing, export, reimportation and validation were verified. The visual review in browser and the physical test of the new watch faces are pending.

## 0.9.8-alpha.3 · SDK to create plugins

- The SDK creates JSON projects, generates V3 files and allows validation and inspection of official V1, V2 and V3 packages. Includes the editable example Brisa with the Ritmo application.
- The generated V3 packages work from alpha 2. To update the firmware, keep Huge APP and full flash erase disabled. Using SDK on your computer requires Python 3 and a C++17 compiler.
- The build for Watchy v2.0, validation of 15 packages, rejection of damaged data and navigation of Brisa and Ritmo were checked in the simulator. The physical test of Brisa is pending.

## 0.9.8-alpha.2 · Independent watch faces, V3 packages and hourly chime

- Activate a watch face adds it to the selector without modifying the home screen. Several watch faces can stay active. The previously installed independents are available and the current choice is retained.
- [Dúo](tests/fixtures/Duo.altiro) groups two applications, two watch faces and icons. The counter is saved from the watch or web panel. The V1 and V2 packages are still working.
- The hourly chime supports personalized stages, even from day to day. The above mode and the initial interval from 08 to 21 are retained.
- To update, keep Huge APP and full flash erase disabled. Install Dúo after updating. Before returning to an earlier version, remove V3 packages and reactivate independent watch faces, as previous managers are unaware of these records.
- Local tests of compilation, storage, validation, schedules, portal, Berry and simulator. The test of this alpha is pending on the watch.

## 0.9.8-alpha.1 · Berry's initial API

- Add state, time, battery, activity, weather and moon readings, and draw two rows, pixels, filled rectangles and text using Berry in optional status watch face.
- Maintains the previous formats. The update uses Huge APP with full flash erase disabled. Local tests cover all 16 combinations of indicators.
- Pulso incorporates navigation, normal and bold text, lines, circles, icon, progress bar and limited vibration. State stops drawing out of its area. Incomplete drawings are discarded and attempts are made to deactivate the plugin after three consecutive execution failures.
- The four state indicators were validated in the Watchy. Pulso was checked in the simulator. Berry programs of this alpha are included in the firmware.

## 0.9.7 · Shared components

- A type 4 package offers a watch face and an app of up to four pages. They share permissions, resources, tone reversal, activation and deletion.
- [Horizonte](tests/fixtures/Horizonte.altiro) add steps, Moon, temperature saved and day advance with Berry. Optional installation. The original five packages and the partition scheme are preserved.
- The update uses Huge APP with full flash erase disabled. Returning to previous versions requires first removing the package combinations.
- Compilation, simulator, validation of manifests and local storage tests exceeded. The watch face and the Horizonte app worked on the Watchy.

## 0.9.6 · Berry's first integration

- Berry engine with an authorized expression for watch faces and formatting applications 1. [Medianoche](tests/fixtures/Medianoche.altiro) optional. The five factory packages and partitions are preserved.
- Medianoche requires installing the firmware 0.9.6 or later first. Previous plugins are still supported. Arbitrary scripts are disabled.
- The independent security bank overtook 13 cases at the Watchy. The 1440 minutes, the validator, storage and simulator were tested locally. The operation of Medianoche was confirmed on the watch.

## 0.9.5 · Security and recovery

- Cleaning stops if necessary metadata is missing or directory reading fails. Recovery alerts if the index replica is missing.
- The panel validates the package before modifying it. Reload the open Plugins tabs before updating. initial settings checks the save before displaying "Ready". [Review and evidence report](INFORME-REVISION-0.9.5.md).

- Safe manual mode with Back + OK when booting and automatic after three consecutive restarts detected by panic or surveillance. The plugins are paused.
- Settings → System → Recovery incorporates joint deactivation, recovery of the five original packages, cleaning of remains, initial settings and factory restoration with two confirmations.
- Redundant copy of CRC-checked index. Writing is protected if both copies fail. Differentiated messages for permissions, format, size, integrity and version.
- Customization and Plugins show occupancy, reservation, available space and counters. The simulator incorporates navigation and recovery confirmations.
- When updating from 0.9.4, keep Huge APP and disable full flash erase. Reading the redundant copy requires a valid published index in NVS.
- Compiled for Watchy v2.0. Simulated storage, cancellation, failed update, corrupt index, low space and local web panel were tested.

## 0.9.4 · External applications

- Cumbre is installed active by default. Mascota, Astro, 18 SEP and Tarot are installed disabled. Each module includes its watch faces and is managed from the watch or phone.
- Dynamic catalog with previous registry migration, customization and plugins space warnings, and pre-shipment size check. Format 1 is maintained and format 2 is added for verified modules.
- The update uses Huge APP with full flash erase disabled. Previous versions do not read changes to the new catalogue. The first start, persistence, deletion, write errors and 275 packages in simulated storage were tested.

- Settings → Plugins allows you to activate, disable and remove external packages from the watch buttons and simulator. The deletion requires confirmation.
- Dynamic menu with declarative applications up to four pages and a counter mode. Includes independent Contador and Panel packages.
- The manager allows you to activate multiple applications, hide them, reverse the tone and choose the counter step. Hold OK within an application opens its settings.
- Applications and watch faces share the available file space.
- Simulator with application loading per session and illustrated guide. Local tests with simulated storage.

## 0.9.3 · Unified selector

- The portal retrieves network, city, coordinates and UTC without revealing the key. Customization rereads settings when you return to the page. The weather cache is retained when changing only the network.

- The external watch faces are incorporated into the selector with name, preview, dynamic counter and activation using OK. The selection is retained when you return to the menu.
- New seven-segment time operation on the watch and simulator. External Main and Classic variants, preserving the originals and the back-up watch face.
- The simulator supports up to eight external files per session. Locally updated, selected, and removed with gaps in the catalog were verified.
- The update retains the packages of 0.9.2 when using Huge APP with full flash erase disabled.

## 0.9.2 · External Watch Faces Manager

- Local panel for installing up to eight packages `.altiro`, update them, reverse the tone, activate one, disable it and remove it. Version check, permissions, integrity and space. Writing and reading in an alternative location before changing the catalog.
- Weather incorporates the maximum and minimum of the day. After updating, sync via WiFi to renew the cache. The forecast of three days is maintained.
- Stopwatch and splits with hundredths in format `HH:MM:SS:XX`. The screen is updated when you press buttons.
- Visual settings in Analog, Companion, Countdown, Principal, Clásica, Summary, Lunar and Activity. Minimal retouching. Pixel, Terminal, Tarot and Cumbre remain.
- Remove Pikachu's watch face and image from firmware and simulator. If selected, Minimal opens. The other identifiers are maintained.
- Illustrated installation guide, MIT license for own code and history update.
- Compilation and local tests completed.

## 0.9.1 · First plugin

Declarative binary format `.altiro`, manifesto, permissions, events, ten drawing and verification operations CRC-32. It incorporates Cumbre with a monochrome landscape, its generator in Python and preview files in the browser.

## 0.9.0 · Modular architecture

Registration of 17 internal modules. System → Files allows you to query SPIFFS space and check the writing, reading, and recovery of a temporary mark. The Huge APP distribution is preserved.

## 0.8.1 · Diagnosis and battery life

Memory measurement during drawing, WiFi and HTTPS. Manual test of discharge, detection of possible recharges and reuse of the preview canvas.

## 0.8.0 · Tarot and customization

- Gallery of 22 arcanes, fixed or daily chart and watch face of Tarot. The full edition refined the illustrations.
- Customization of watch faces, information strips, menu order and shortcuts from the phone.
- Reorganization of settings, revision of icons and Chilean flag in 18 SEP. Three-day forecast, repeat timer and use documentation.

## 0.7.2 · Access by QR

QR code to enter the temporary network from the phone without transcribing the password.

## 0.7.1 · Configurable city

City selection from the portal, search for coordinates and use of location in weather and Astro.

## 0.7.0 · Astronomy

Lunar phases, sunrise and sunset of the Sun and Moon and twilight with local calculations.

## 0.6.2 · Synchronization

Progress and result screens, time query with seconds and random temporary password.

## 0.6.1 · Connection from the phone

access settings and portal response. The WiFi display remains available during the setup.

## 0.6.0 · WiFi and weather

Clock temporary network, web configuration form, Internet time synchronization and Open-Meteo weather conditions.

## 0.5.0 · Activity

Reading BMA423, steps, history, daily goal and estimates of distance and calories. watch face activity and battery tracking.

## 0.4.1 · Timer warning

Three pairs of brief vibrations separated by half a second. One click cancels the rest of the warning.

## 0.4.0 · Time Tools

Monthly calendar, alarms and repetitions, stopwatch with splits, editable timer and hourly chime configurable.

## 0.3.1 · Legibility

Pixel enhancements with daytime and nightscape, support of the ñ and tildes, correction of the position of the buttons in Tests and screen complete default refresh of 30 minutes.

## 0.3.0 · settings and diagnosis

Direct access, screen options, vibration, battery, physical testing and system data.

## 0.2.1 · watch faces

Recovery of simulator designs, adjustment of Terminal typography and analog handles above the subspheres.

## 0.2 · First firmware

Adaptation to Watchy v2.0, navigation with four buttons, watch faces, pets and editing of the name on the watch.

## 0.1 · Prototype

Local electronic ink simulator, personalization, advance of time, lunar phases, timer and three pet breeds with care and evolution. Updating the hour per minute and return to the watch face after two minutes of inactivity.
