# AltirOS · Roadmap and plugin system

**English** | [Español](AltirOS-Hoja-de-ruta-y-plugins.es.md)

**Baseline 0.9.10-alpha.3 in tests · Target 1.0.0**

Planning document for Watchy v2.0 with ESP32-PICO-D4, electronic ink display 200 × 200 and 4 MiB flash. The manager supports watch faces, applications, packages with various components and official modules. The boxes allow to follow the progress.

## Objective

Install and update watch faces, applications and resources from the phone, without connecting the watch via USB or recompiling the firmware every time. The kernel will continue to function even if all plugins are removed. A function that needs new core capabilities may require upgrading of AltirOS.

## Road map

[History by version](CHANGELOG.md). 0.9.9 is implemented and pending physical validation. The new original watch face that will replace the retired design is no longer assigned version.

- [x] **0.8.1 · Stabilization.** Correct errors, audit flash and measure free RAM during portal, HTTPS queries and drawing. Register battery life reference.
- [x] **0.9.0 · Modular architecture.** Separate the kernel from the modules and enable the file system. Verify useful space and recovery before deciding whether to change partitions.
- [x] **0.9.1 · Declarative plugins.** Define Package `.altiro`, the manifest, the graphic instructions, the events and the first test watch face.
- [x] **Before or as part of 0.9.2 · Watch faces design.** Refine the composition, typography, margins and contrast so that each watch face has its own identity and the time is read at a glance in electronic ink of 200 × 200 to 1 bit.
  - [x] Redesign Analog, Companion, Countdown, Principal, Clásica, Summary, Lunar and Activity.
  - [x] Give a subtle touch to Minimal. Maintain its simplicity and fine tune proportions, alignment and spaces.
  - Keep Pixel, Cumbre, Terminal and Tarot unchanged.
- [ ] **0.9.2 · Web manager, weather and stopwatch.** Install, configure, update, activate, disable, and uninstall packages from your phone.
  - [ ] **Weather.** Show on the main screen the maximum and minimum currently planned at °C next to the current temperature. Keep the forecast for the next three days.
  - [ ] **Stopwatch.** Show formatting time `HH:MM:SS:XX`, with two figures for the hundredths of second (00 to 99), when consulting, pausing or dialing a spin. Refresh the screen only when you press a button. Check the real measurement accuracy on the watch, even after deep sleep.
- [ ] **0.9.3 · watch faces.** Unified dynamic log and selector with preview. Gradual migration to independent files, with Minimal integrated as backup. Verify consumption and readability on the watch.
- [ ] **0.9.4 · Applications.** External applications, dynamic menus and plugin settings implemented. Includes application and watch face packages, dynamic catalog, space alerts and active Cumbre pre-installation next to Mascota, Astro, 18 SEP and Tarot disabled. Validate Counter and Panel on the watch and test activation, deactivation and removal from Settings → Plugins.
- [ ] **0.9.5 · Security and recovery.** Implemented safe mode, redundant index, package checking, restoration and cleaning. Local tests completed. Validate on the watch starters, power outages, times, dynamic memory and battery life before closing.
- [x] **0.9.6 · Scripts.** Berry selected by memory and latency. Isolated tests passed in Watchy. Initial integration limited to an approved expression. The user confirmed the hardware operation. The electrical measurement is postponed.
- [ ] **0.9.7 · Shared components.** Explicit exports, shared resources and widgets for an app and a watch face per package. Horizonte needs to be validated in hardware.
- [x] **0.9.8 · SDK, documentation and visual editor of watch faces.** Publish the format specification, API, examples, validation tools and a developer guide.
  - [ ] Add brief and accurate comments to facilitate code reading to AI developers and assistants.
    - At the beginning of each file, summarize in one or two lines its objective and its responsibility within AltirOS.
    - Before each function or method, indicate what it does and what its parameters mean. Clarify units, return value and side effects when relevant. Avoid repeating the obvious.
  - [x] Integrate a web editor into the simulator to create unprogrammed watch faces, with a canvas of 200 × 200 pixels and real-time preview at 1 bit.
  - [x] Allow to drag and sort by layers the time, texts, images, figures and battery indicators, steps, weather and astronomy. Offer selection of fonts and sizes.
  - [x] **Alpha 1 · States for widgets.** The experimental watch face State consults if there is at least one alarm enabled, if the stopwatch is running, if the timer is running and if the hourly chime is enabled.
  - [x] **Alpha 1 · API of resident programs.** Drawing, plain and bold text, pages and buttons of Pulso, limited vibration and recovery after execution errors. The four state indicators were validated in the Watchy. Pulso was also validated in the Watchy.
  - [x] **Alpha 2 · hourly chime.** Settings → hourly chime saves mode and interval, including nightly stretches. Default shut down, starting time from 08 to 21.
  - [x] **Alpha 2 · Catalogue and experimental V3.** Multiple activation, independent selection, icons, permissions and counter per package. Dúo available for physical testing.
  - [x] **Alpha 3 · SDK.** JSON Project Generator, V3 build, package validation and inspection, guide and example Brisa with Ritmo, checked in Watchy.

  - [x] **Beta 1 · Indicators in the visual editor.** Add four optional widgets to display those states in the AltirOS Studio watch faces and allow them to simulate in the preview.
  - [x] Convert images to 1 bit and display the estimated size of the package.
  - [x] Import and edit watch faces V1 or extracted from V3, validate and export watch faces independent V1.
  - [x] **Beta 1.1 · Studio.** Guides, date and time formats, lunar phase, circles, icons, bars and combinable state layers. Configurable analog dial and Selene and Órbita examples available to test on the watch.
  - [x] **Beta 2 · Migration.** Cumbre at V3 declaratory. Mascota, Astro, 18 SEP and Tarot on V3 official with SHA-256 verification. Transactional migration without altering states, preferences or resources. Local evidence of lack of space, write failure and custom Cumbre conservation. Physical evidence pending.
  - [x] **Beta 3 · Installation and compatibility.** Pre-validation on the phone, write and component controls, optimized CRC, local feedback and regression tests. Physical proof pending.
- [ ] **0.9.9 · Stable candidate.** Measure stability, battery life, sleep, compatibility and recovery on the physical watch.
  - [x] Default English and Spanish in Settings → Language. Independent watch and HTML settings. The mobile panel follows the language of the watch.
  - [x] Days, months and dates located. Reusable catalogues, bilingual texts in Studio and SDK, Brisa 1.1.0.
  - [x] Transfer the five experimental packages to internal testing and update downloads and documentation.
  - [ ] Test the Watchy language change after restarting, the mobile panel and the two views of Brisa.
- [x] **0.9.10-alpha.1** Restricted Berry scripts, app API, SDK and Vasos. Vasos worked on the physical Watchy.
- [x] **0.9.10-alpha.2** Visual app editor and interactive simulator.
- [x] **0.9.10-alpha.3** Shared app and face state, persistent count, goal and daily reset, linked Studio editor, dynamic text, progress bars and conditional images. Vasos 1.1.0 includes hidratacion.
  - [ ] Verify updates, rollover and settings on Watchy. Extend the fixed fields to user-defined named variables and configurable settings in the watch and phone panel.
- [ ] **0.9.10-beta.1** Performance, safety checks, examples and developer documentation.
- [ ] **1.0.0 · First stable version.** Close the supported API, distribute the kernel, validated plugins, manual, and update and recovery instructions.

### After 1.0.0 · No assigned version

- [ ] Integrate Bluetooth and phone notifications into AltirOS. Measure the impact on the battery life and check the coexistence with WiFi.
- [ ] Plan a complementary app for Android and iOS with Flutter as proposed technology. Evaluate on each platform the permissions and the connection and notification delivery options.

## Memory budget

The full 0.8.0 compilation uses the Huge APP without OTA schema of Espressif 4.0.0. Figures come from the local compilation and partition table `huge_app.csv`.

| Resource | Capacity or consumption |
|---|---:|
| Physical flash | 4 MiB |
| Application partition | 3,145,728 bytes |
| Reference firmware 0.8.0 | 1,450,218 bytes · 46 % |
| Margin on Application Partition | 1,695,510 bytes · 1.62 MiB |
| SPIFFS file partition | 917,504 bytes · 896 KiB |
| Guidance budget for SPIFFS | 672 KiB before discounting other files and reservations |
| Static global RAM | 58,096 of 327,680 bytes · 17 % according to compiler |

The free space of the application partition does not automatically add up to plugin storage. [Espressif estimates that SPIFFS can reliably leverage around 75% of its partition](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/storage/spiffs.html). Before allocating quotas you have to measure the actual occupancy and reserve space for updates and recovery. The static RAM also does not reflect the peak consumption of WiFi, TLS, JSON, images or an interpreter.

Modularity allows you to choose which to install. The plugins engine and installed packages also consume flash. Real savings should be measured before modifying the partition table and preparing a migration that protects settings and pets.

## Proposed architecture

### Permanent core

- Display, graphic engine, screen refresh, buttons and vibration.
- Clock, date, battery, accelerometer, energy and deep sleep.
- Configuration, WiFi, web server and, when available, Bluetooth.
- File system, plugin manager, permissions, API and recovery.
- Default watch face and access settings even if a package fails.

### Five Families of Plugins

| Family | Examples |
|---|---|
| Watch faces | Terminal, analogue, Cumbre, Tarot |
| Applications | Calendar, Virtual mascot, astronomy |
| Widgets | Battery, steps, temperature, lunar phase |
| Graphic packages | Icons, fountains, illustrations, pet breeds |
| Services | Weather Providers, Synchronization, Notifications |

An application may include its own watch face. Separate illustrations and logic will allow changing the deck of the Tarot or adding pets without replacing the corresponding engine.

### Choice of engine

| Option | Advantages | Limits and decision |
|---|---|---|
| Declarative | Low RAM usage, narrowed instructions, easy distribution | Stage one. The kernel must know every operation |
| Scripts with Lua or Berry | Rules, conditions and states of its own | Second stage if tests allow to limit CPU, RAM and permissions |
| Compiled native modules | Maximum flexibility and potential performance | Postponed for binary compatibility, hardware access and recovery |

The recommended approach is hybrid. Start with a declarative format for text, time, date, images, shapes and shared data. Evaluate scripts later, for example for rules of evolution of a pet.

### Initial estimates per package

They are approximations in KB, not limits or measurements of finished packages. They depend on the compression, resources and functions shared by the kernel.

| Package | Estimated KB |
|---|---:|
| Terminal | 2–5 |
| Analogue | 3–8 |
| Cumbre | 1.94 |
| Tarot | 65–85 |
| Virtual pet | 15–35 |
| Astronomy | 15–30 |
| Weather | 5–15 |
| Calendar | 3–8 |
| Physical activity | 5–15 |
| 18 SEP | 2–5 |
| Collection of icons | 5–20 |

As a real reference, Tarot's current 22 bit maps occupy 63,536 bytes at 152 × 152 pixels and one bit per pixel, without counting text or code.

## Installation from the phone

1. Download the file `.altiro` on the phone before connecting to the watch's temporary network.
2. Open **Settings → WiFi → Set up**, press Up and scan the QR. You can also enter the temporary password.
3. Open **http://192.168.4.1/** and enter **Manage Watch Face Plugins**.
4. Select the file and press **Review package**. Review version, size, permissions, compatibility and remaining space.
5. Validate the package before activating it. If an update fails, keep the latest functional version.
6. Enable the package or invert its colors, then close the network to return to low-power operation.

The manager will display busy and available storage, name, version, size and status of each plugin. It will allow you to update, configure, activate, disable, uninstall, reorder, export the settings and restore initial values. Deactivate retains the file. Uninstalling frees up space and should clarify what happens to saved data.

## Conceptual format .altiro

Example for a future version supported by scripts. In the first stage a declarative description would be used instead of `main.script`. The container, the final scheme and the signature mechanism remain to be defined.

```text
Tarot.altiro
├── manifest.json
├── icon.bmp
├── settings.json
├── main.script
├── assets/
│   ├── el_loco.bmp
│   ├── el_mago.bmp
│   └── la_papisa.bmp
└── textos/
    └── significados.json
```

Example of manifest

```json
{
  "name": "Tarot",
  "id": "tarot",
  "version": "1.0.0",
  "author": "Relojes Altiro",
  "minimumOS": "1.0.0",
  "type": ["application", "watchface"],
  "permissions": ["clock", "storage"],
  "refresh": "minute"
}
```

Validate the identifier, system version, internal paths, sizes, resources, requested permissions, and integrity before installing. To distribute third party packages, define how to authenticate their origin and revoke faulty versions. Keep the data of each plugin separate from the credentials and preferences of the watch.

## Proposed API for Developers

| Conceptual functions | Liability |
|---|---|
| `clock.time()`, `clock.date()` | Local time and date |
| `battery.level()`, `activity.steps()` | Battery and steps |
| `weather.current()`, `moon.phase()` | Last weather saved and lunar phase |
| `screen.text()`, `screen.image()`, `screen.circle()` | Text, bitmaps and figures |
| `motor.vibrate()` | Request vibration within the system policy |
| `storage.save()`, `storage.load()` | Plugin Private Preferences and Data |
| `buttons.onPress()` | Receive authorized pulses |

Plugins will reuse kernel services. For example, a temperature-showing watch face should read the shared cache without opening a WiFi connection every minute.

## Events and battery life

| Event | When it runs |
|---|---|
| `onOpen` | When opening the application |
| `onClose` | ♪ On the way out ♪ |
| `onButton` | Pressing a button |
| `onMinute` | When changing the minute with the visible watch face |
| `onDay` | When processing the change of date in a timely awakening |
| `onSync` | During an authorized synchronization |
| `onAlarm` | Beating an alarm |

The core will decide when to wake up and refresh the electronic ink. An inactive plugin should not keep the ESP32 awake. Limit running time, RAM, storage, network, vibrations and screen refresh frequency. Keep the watch back after two minutes of inactivity, with the explicit exception of the WiFi portal. Keep spot alerts such as screen refresh at the end of Timer.

## Catalogue and future tools

A free repository in GitHub could organize downloads without maintaining a server of its own.

```text
AltirOS-Plugins/
├── watchfaces/
├── applications/
├── widgets/
├── themes/
├── services/
└── catalog.json
```

The packages would first be downloaded to the phone. Later, the panel could display a catalog with previews and compatibility. Internet access will have to be resolved when the phone is connected to the watch's temporary network.


## First recommended test

After the audit, install a simple declarative watch face from the phone. Check that you can display time, date and battery, keep your settings when restarting, respect the sleep, and uninstall without affecting the watch. Repeat with a corrupt package and an interrupted update. Compare consumption to 0.8.0 before migrating the remaining applications.

## First compatibility exercise

See the [technical guide](Documentacion-tecnica.md) for current limits.

1. Follow [phone setup](Manual.md#phone-setup) and install [Brisa](SDK/brisa.altiro).
2. Keep Cumbre enabled. Confirm both faces appear and Ritmo opens from the app menu.
3. Switch languages and check dates and bilingual labels. Restart and verify the selection persists.
4. Disable Brisa, check that its components disappear, then enable it again. Test recovery separately with saved copies of your packages.
