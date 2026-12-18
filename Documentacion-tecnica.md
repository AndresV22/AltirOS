# AltirOS 0.9.10-alpha.3 · Technical documentation

**English** | [Español](Documentacion-tecnica.es.md)

## Shared state

V3 keeps the 6 counter bits in the slot. Bytes 2 and 3 of record 37 specify the initial goal and reset flag. Namespace `altir103` stores the goal, flag and local day per package ID. Operations 38–43 display the count, goal, ratio, progress, conditional bitmap and dynamic text. Updates can append faces after the existing component IDs. Firmware alpha.3 is required for these records.

## Simulator sources

Edit simulator/index.html and the files it includes. The views and styles folders contain the interface. Controllers handle input. Components share drawing code and the pixel font. The berry folder interprets the API subset in JavaScript and packages V3 files. The watch runs Berry itself. The simulator models the buttons and state, while memory limits and physical timing require hardware tests.

Run `python3 simulator/build.py` to regenerate AltirOS.html and `python3 simulator/build.py --check` to verify it. The builder embeds the language catalogs and SDK/vasos.be. Run `python3 i18n/build.py` after translating the firmware.

## Berry apps

A V3 package can carry a single scripted app alongside watch faces. Its V1 component uses operation 37, minimum 0.9.10, one record and a null-terminated ASCII asset. The SDK and firmware share the grammar in Script10.h. The 6 state bits belong to the package. Only OK commits them. See the [API](SDK/API10.md).

## Localization in 0.9.9

The 0.9.10-alpha.3 firmware occupies 1,650,046 bytes of program and 58,448 of global RAM in Watchy v2.0 with Huge APP. The NVS choice uses the independent key `altir02/lang99`. The value 0 corresponds to English and 1 to Spanish. If the key is missing or its value is unknown, English is used. The sleep cycles retain the identifier in RTC memory. The boot again associates the names of days and months without saving pointers in NVS.

The simulator and Studio use `altir.language` in browser storage. The watch portal selects its pages when responding to each request. Catalogs translate the labels without changing application identifiers or the order of their options. Automatic dates follow the language convention and explicit date layers respect its format.

To maintain the translations, edit [the watch catalogue](i18n/watch.en.json) or [the web catalog](i18n/web.en.json) and run `python3 i18n/build.py`. The tables and templates of the firmware and the catalog embedded in AltirOS.html are regenerated. HTML works without a server or external language files. To incorporate another language, you have to add your catalog, expand the generator and register your profile in Locale99.h and locales99 of HTML. It retains the persistent indexes. The current bilingual format has two variants and a future language can reuse the base until the format is expanded.

Run `python3 tests/run99.py` from the root. It includes the above tests and checks the preference with NVS substitutes and browser storage, dates and the import and export of bilingual texts. Tests with the watch and a real phone are pending.

## Platform and compilation

Watchy v2.0 with ESP32-PICO-D4, 4 MB flash, accelerometer BMA423 and 200×200 monochrome display. The reference compilation uses the package of Espressif 4.0.0, Huge APP partition of 3 MiB without OTA and load speed of 115200. The [manual](Manual.md) explains the controls and [LEEME](AltirOS/LEEME.md) the installation.

With GxEPD2, Adafruit GFX, Time, DS3232RTC and Rtc_Pcf8563 installed, run from the folder containing AltirOS.html

```sh
arduino-cli compile --fqbn esp32:esp32:watchy:Revision=v20,PartitionScheme=huge_app,UploadSpeed=115200 AltirOS
```

The 0.9.7 compilation takes 1,584,018 of 3,145,728 bytes of application and 58,128 of 327,680 bytes of static RAM. The indicated RAM does not include dynamic TLS, WiFi or JSON bookings. Rtc_Pcf8563 declares AVR architecture and generates a warning in ESP32.

## 0.9.8-beta.3 · Installation and testing

Watchy v2.0 with Huge APP uses 1,604,146 of 3,145,728 bytes of program and 58,504 of 327,680 bytes of static RAM. Table CRC-32 of 16 entries retains the polynomial and the result. Time and consumption were not measured on the watch.

The browser compares the three version numbers and checks the CRC of V1 and V3 declarative. The firmware again validates the file and applies SHA-256 to the official modules. Writes require local Host and Origin equal to `http://192.168.4.1`. The temporary network continues to use a random key.

From the root of the project, run `python3 tests/beta98.py` with Python 3, Node.js and C and C++17 compilers. OpenSSL and zlib development libraries are also needed in Linux. The component reader, panel validation, packages, schedules, Berry and catalog recovery are tested. The local environment simulates storage. The WiFi connection of the phone, screen and sleep require hardware.

## Migration of 0.9.8-beta.2

The build for Watchy v2.0 with Huge APP takes up 1,602,434 bytes of program and 58,504 bytes of global RAM.

The V3 format distinguishes type 4 declarative packages from official type 3 modules. Cumbre groups together an intact V1 component. Mascota, Astro, 18 SEP and Tarot retain their ABI RV32, manifest of components, resources and permissions; the revision of the container is 3 and the version of the package 2.0.0. The eight prints of Hashes94.h recognize the four old V2 images and the four new V3 images. No third party RV32 code executed.

Storage09.cpp migrates the factory packages present using the alternative bank and the same persistent identifier. External declarative components do not require migration. The Cumbre update requires byte-byte matching of the previous component to protect the modifications. The preferences records and partition scheme remain compatible. Berry is preserved for Pulso and resident script work.

The official subtype can be inspected and validated with the SDK, and reconstructed with Plugins/modules/build.py. Studio edits the declarative watch faces as Cumbre. Official modules continue to be developed in C++ for their data and performance needs.

## Studio of the 0.9.8-beta.1.1

The build for Watchy v2.0 and Huge APP takes up 1,601,722 bytes of program and 58,504 bytes of global RAM. The validator limits each component to 96 instructions, 240,000 pixels of accumulated area and 8192 bytes. They are limits of work and memory. The images are packed in rows.

[StudioWidgets.h](AltirOS/src/StudioWidgets.h) uses the civil time for bars and date, and converts to UTC to calculate the lunar phase. The analog dial uses the minute of the day to position both hands and supports 32 to 200 pixels in diameter. The texture of 96 × 96 is shared between sizes. Indicators are drawn during regular watch face refreshments. Operations 13, 14 and 17 are calculated in C++ and historical literals of 13 and 14 continue to be valid. Pulso keeps the Berry engine.

The header stores the numerical version 0.9.8. Alpha and beta revisions are distinguished by the instructions that the firmware recognizes. A rejection of drawing, events, or permissions may indicate that the watch uses a previous revision.

## Studio of the 0.9.8-beta.1

Studio runs within AltirOS.html. Convert images to a bit and use the dimensions of the classic Adafruit GFX font. The glyph license is included in the HTML. The editor checks the format limits before downloading the watch face. The preview and simulated states are processed in the browser. The watch draws the indicators during the usual refreshments.

The Watchy v2.0 compilation with Huge APP occupies 1,594,798 bytes of program and 58,504 bytes of global RAM.

## SDK of 0.9.8-alpha.3

[altiro.py](SDK/altiro.py) generates V3 and derives permissions, page masks, shared icons and CRC from each component. [validar.cpp](SDK/validar.cpp) compiles firmware rules for V1 and V3 in a temporary directory. For V2, SHA-256 is compared with the corresponding entry for Hashes94.h. The output is replaced after validation on the same file system. The installation also depends on the space and version present on the watch.

The program occupies 1,594,486 bytes with Huge APP and uses 58,504 bytes of global RAM. The [SDK guide](SDK/README.md) describes the layers and boundaries.

## Catalogue and schedule of 0.9.8-alpha.2

With Huge APP, the program occupies 1,594,486 of 3,145,728 bytes. Global variables occupy 58,504 bytes. The size of the dynamic RAM available in execution depends on the package and the active services.

The [V3 format](Plugins/Formato.md#v3-experimental-de-la-098-alpha2) use a 24 byte input per package. In all versions the flag bit 2 indicates deactivation and catalog.active identifies the slot chosen plus one, or zero for an internal clock face. In V3 the bit 7 identifies the format, bits 3–4 count applications and 5–6 count watch faces. The byte 21 stores the internal selection in the lower two bits and the counter in the upper six. Previous records ignore that byte. The web command P uses the current identifier and version followed by an equal sign and two digits from 00 to 63.

Schedule04 holds 40 bytes. The final three bytes are used for start, end and mark 0xA7. When loading a previous record the mode is retained and the limits to 8 and 21 are initialized. The watch evaluates both hours and only writes when confirming.

## Initial API of 0.9.8-alpha.1

The build for Watchy v2.0 with Huge APP occupies 1,589,934 bytes of application and 58,488 bytes of global RAM. [The Test API](SDK/API-alpha.1.md) documents the queries and the State drawing. A resident program is used and rows are applied after Berry finishes correctly. The 16 combinations of states passed at the local bank. All four indicators were checked on the watch. Pulso was tested locally and physical validation is pending.

## Shared components of 0.9.7

The compilation adds 1660 bytes and retains the static RAM of 0.9.6. 1,561,710 bytes of application remain. The binary occupies 1,589,328 bytes.

The [manifesto CMP1](Plugins/Formato.md#paquetes-combinados-de-la-097) declares the kernel widget dependencies. Resources are shared within the file. There are no references to other installed packages. The slot still occupies 24 bytes. Bit 6 identifies the combined type. Enable enable both entries and select the watch face is a standalone operation. Deactivate or remove the selection clean in the same transaction. Safe mode omits both views.

The temperature reads the watch cache and lunar illumination uses the core calculation. A second fixed Berry expression is added for the daily advancement, with the same limits. There are no additional awakenings or connections. The figures in the following sections are historical.

## Berry at 0.9.6

The compilation adds 76,944 bytes of program and 24 of static RAM over 0.9.5. 1,563,370 bytes of application remain. The packaged binary occupies 1,587,664 bytes. Subsequent audit actions 0.9.5 are historic.

[Berry](AltirOS/src/berry/LICENSE) comes from revision 9f6fbc97da31881e12391b1c2812bd0b33500c12. The [profile](tests/motores/perfil.py) and the [tests](tests/motores/README.md) document the boundaries. The manager validates the text of operation 13 by exact match. The engine runs the constant copy of the expression and only receives the minute of the day. A VM is created and destroyed by drawing this component. There's no added awakening. The 32 KiB quota applies to engine assignments, not including native battery. The execution is cut off at 16 controls of 1024 instructions.

The [physical record](tests/motores/seguridad-watchy.csv) shows 13 cases passed by the standalone test harness. The peak of 32,156 B corresponds to the deliberate exhaustion of the quota. It does not represent the normal use of Medianoche. Run `python3 tests/berry96.py` to validate the included engine and formatting restrictions. The test integrated into the Watchy is still pending.

## Audit 0.9.5

| Measure | 0.9.4 | 0.9.5 |
|---|---:|---:|
| Program according to Arduino CLI | 1,496,070 B | 1,505,414 B |
| Static global RAM | 58,064 B | 58,104 B |
| Application margin according to compiler | 1,649,658 B | 1,640,314 B |

The .bin application file occupies 1,510,720 B with its packaging. The watch uses ESP.getSketchSize() and rounds the KiBs. The partition table is maintained. Huge APP assigns 3,072 KiB application, 896 KiB SPIFFS, 20 KiB NVS, 8 KiB data OTA and 64 KiB dump. The rest corresponds to the original 36 KiB reserved.

The compilation adds 9,344 bytes of program and 40 bytes static to the 0.9.4 modular. Installation copies are included in this measure. It is left to measure peaks of RAM and physical battery life.

## Recovery of 0.9.5

The first boot with a valid catalog checks the replica and writes it if missing or different. Each row change is prepared in the alternate bank. It is checked before publishing the metadata in NVS. Then the index is replicated in the previous bank. Changes that only select another watch face update NVS. An interruption during the replica can leave a single current copy. The next start will try to repair it. Only one bank whose size and CRC match the published metadata is accepted. The mechanism does not restore damaged individual files or reconstruct NVS.

If catalog94 is missing and there are still index banks, changes are blocked. Cleaning uses a map of 448 bytes and requires completion of the listing before deleting. The portal sends each command as operation, position, two points and version identifier, for example `X0:mascota@1.0.0`. See [review report](INFORME-REVISION-0.9.5.md).

Recovery95.h limits cleaning to the canonical names of AltirOS banks without reference in the index of a verified volume. Rescue95.h controls navigation and confirmations. The full reset removes AltirOS data by key and does not format the entire flash. It's not an atomic operation in front of power cuts.

The boot marker in RTC_NOINIT is armed in each wake-up and cleaned before deep sleep. It counts panics and restarts by consecutive watchdog, without periodic writing of preferences. Safe mode omits module execution, automatic installation and external watch faces. The user can operate the manager and keep the packages.

Validated reading avoids repeating the CRC in the declarative drawing. Format 2 packages retain SHA-256 verification. Tarot remains the largest and needs an adjoining reservation for the package in addition to the running machine. Measure the minimum heap, SPIFFS time and consumption of each watch face on the device before attributing battery life improvements.

### Reproducible local test

From the repository root, run `python3 tests/storage95.py`. Requires C++17, zlib and CommonCrypto in macOS or OpenSSL on Linux. The test harness replaces NVS and SPIFFS in a temporary directory. Checks other people's memory, pre-installation, invalid files, lack of space, interrupted publication, deletion, recovery of a copy and blocking both. He doesn't access the device.

## Pre-installed packages

The installer uses five compressed copies of the Plugins folder. At startup it decompresses one at a time with miniz, validates the content and publishes the file along with the install bit in the index. Automatically prepares a SPIFFS partition with the expected direction and size if all its bytes are FF. A busy memory that cannot be mounted is protected. On a unmarked mounted partition it is requested to verify Files. If the installation is missing or failing, check Files and the catalog before continuing.

Cumbre is activated if there is no other external watch face in use. The other four files are installed disabled. An existing identifier is not overwritten. After correct installation, removing a file retains the pre-installation mark. Total flash erasing also removes those marks. Switching ALTIR_PREINSTALL to 0 in Factory94.h excludes installation copies of the following compilations.

Machine94.h interprets RV32IM with read-only program memory, 8 KiB stack, status copy and a maximum of three million instructions per call. Run94.h shares the reading between a key and the drawing of the same awakening. The kernel retains the status model, historical identifiers, icons and calculations shared by other watch faces. Applications, own navigation and drawing resources are loaded from external files. Names and ages survive deactivation. The web simulator reproduces the screens with JavaScript.

The modules in format 2 are validated against the four prints compiled. The validity of format 1 depends on its structure and CRC. [Format and generation](Plugins/Formato.md).

## Local package management

Settings → Plugins runs through occupied slots, including deactivated applications. Share orders A, D and X of the web manager. Only a short press of OK on Delete in the confirmation runs X. The navigation consults the catalog in memory. Local tests with simulated storage cover reactivation, count preservation, cancellation, deletion, return to integrated watch face and empty catalog.

## Declarative applications of 0.9.4

Tickets are 24 bytes. Bits 0 to 5 indicate inversion, application, deactivation, counter, five step and module with watch faces. Counters use two bytes of RTC memory for physically possible position. Its contents are restarted when you lose power.

The menu combines nine basic functions and the four optional modules with declarative applications from identifier 17. Shortcuts and configurable order retain historical IDs. The menu path does not reserve a variable size list in the stack.

Navigation, counter update, investment, option storage, deactivation and deletion were tested in a local bank with simulated NVS and SPIFFS. Physical mounting, buttons latency, battery life and hardware RAM usage remain.

## Selector of the 0.9.3

The selector omits the removed IDs 5 and 13 and the disabled package watch faces. From Alpha 2 three navigation positions per slot are reserved, omitting those that lack a enabled watch face. Minimal is always available.

LCD093.h draws HH:MM using bevelled segments with one mask per figure. The main and classic external variants use operation 11. No additional sources or soft drinks are required per second.

## Web Preferences

GET /profile returns city, SSID, UTC and coordinates resolved without displaying password. An empty password retains the key with the same SSID. GET /data returns all 31 design fields. The portal reloads both forms in pageshow. Personalization is applied when you go out with Back. Writes were tested with a form and simulated responses.

## Watch Faces Manager

Portal092.h serves GET /plugins and GET /catalogue. The JSON response is sent by fragments. POST /plugins accepts a binary of up to 65,535 bytes or a command followed by the decimal index. A active, D deactivates, I inverts, S changes step, P saves counter V3 and X removes. The service checks the origin and type of content.

Index94.h imports NVS plugins92 registry. The first writing publishes two types of data. SPIFFS contains the catalogue in alternate banks and NVS retains in catalog94 the active bank, CRC, number of positions, selected watch face and installation marks. The firmware rereads the index before publishing. The first 32 positions fit in the RTC cache. For larger catalogues RAM is reserved and the index is recharged when awakening. Back to the old firmware does not synchronize the catalog.

The capacity depends on SPIFFS and available RAM. The defensive height is derived from the physical size of the partition and the minimum of two pages of 256 bytes per file. It doesn't mean that so many packages can be installed. The panel takes 75% of the useful capacity, subtracts the use, 8 KiB and margin for both indices. When you download 64 KiB available alerts without blocking small files.

Cumbre is validated and loaded as any formatted watch face 1. PluginView091.h draws the selected package. The preview uses a canvas of 200 × 200 pixels.

The stopwatch calculates hundredths with integer division of the time spent in milliseconds. To reduce the effect of the pulsation duration, the sample is used before the button is released. There's no soda every 10 ms.

Local management tests used temporary files and substitutes for SPIFFS and NVS. Installation, tone change, activation, reloading, updating, rejection of altered files, insufficient space, save failure, deactivation and deletion were exercised. Communication from the phone and actual consumption require physical evidence.

Audit081.h uses the ESP-IDF local heap monitor for 8-bit internal memory. Keeps the lowest value per operation in RTC memory from boot. The portal includes start, handling requests, QR and closing. HTTPS includes the request and its cleaning, without the subsequent JSON analysis. The drawing includes paint outside the portal. The minima don't add up. The audit081 record occupies 40 B of RTC memory.

The strip preview reuses the canvas from 200 × 200 to one bit. The ascending path avoids overwriting rows still pending reading. A temporary reservation of 5,000 B is removed. In 0.9.1 520 preview outputs were compared from the local test bench with 0.9.0, pixel to pixel, no difference. There are 13 watch faces, 20 custom combinations and 2 themes.

The portal limits the reading of the RTC to one per second. A pending alarm allows you to continue using the QR and is presented when you close the network. The timer is checked every 250 ms during the portal. The discharge test takes samples that are already performed at awakening and saves the final result in run081. It does not introduce periodic awakenings or additional writes per sample.

The physical reference of battery life and the minimum of RAM are pending measurement. Follow the protocol of [manual](Manual.md). The capture uses test values. The version has not been installed on the device.

## Architecture and storage 0.9.2

Modules09.h maintains 17 stable identifiers for integrated modules, including those opening from settings. Built09.h connects opening, input and drawing. The kernel retains sleep, warnings, shortcuts and preferences writing. The shared subscreens maintain their internal navigation. Registration is static and resources remain in firmware.

Storage09.cpp mounts SPIFFS when you view Files, manage packages, or draw an external watch face and unmounts it when finished. Only supports unencrypted spiffs partition at 0x310000 of 0xE0000 bytes. If mounting fails, check the entire region in blocks of 1024 bytes before allowing initial preparation. A single byte other than 0xFF or a reading error prevent formatting. No additional periodic work is scheduled.

In the initial preparation or with OK, alter09.tmp is written, closed and reread, renamed to alter09.id and checked after reassembly. A full time mark can be recovered with OK. A partial or incompatible registration is protected. This test checks a small mark and does not guarantee recovery from any cut. The estimated margin is max(0, total × 3/4 − used). The 896 KiB allocated includes the internal cost of SPIFFS.

The local bank simulated the partition controller and used temporary files to test reading, insufficient space, mounting failure, incorrect layout, pending mark and conflict. The watch reported 1 KiB occupied from 816 KiB after initializing at 0.9.1. Huge APP is maintained. The measurement does not include an shutdown test during a writing.

## Modules and execution flow

| Archive in AltirOS | Liability |
|---|---|
| AltirOS.ino | Read the activation reason, process warnings and presses, coordinate network, drawing and sleep |
| Src/State.h, Plugins/modules/Pets.h, src/Daily.h | Status, pets, menu history and order |
| Src/Navigation.h, Interface.h, Icons.h | Selection, return, shortcuts and icons. The flag uses a drawing of 36 × 24 pixels |
| Src/TimeTools.h, TimeActions.h, TimerAlert.h, TimeViews.h | Temporization, alarms, pulse interruption and presentation |
| Src/Online.cpp, Online.h, OnlineViews.h, PortalQR.h | Local HTTP portal, QR, profile, NTP, geocoding and weather |
| Src/Astronomy.h, Plugins/modules/Astro.cpp | Shared lighting and astronomy module |
| Src/Steps.cpp, DailyViews.h | Sensor, activity and battery estimates |
| Src/Views.h, ExtraFaces.h | Selection of drawing and watch faces |

The watch face is updated per minute or pulse. The other screens return to the start after 120 seconds of inactivity except WiFi and its portal. By beating the timer, due04 marks the end before issuing pulses. If Timer remains open, it is repainted once after the sequence. A pulse during the alert is consumed by silencing it. The next OK starts the saved duration again.

## Data compatibility

The alter02 preference space maintains state, prefs03, daily05, schedule04 and profile06. To update it retains the partition scheme and disables flash deletion. Table menu08 retains the above identifiers and changes its visual order to 0, 9, 10, 11, 12, 4, 13, 14, 1, 5, 6, 16, 2. Indexes 3, 7, 8 and 15 are still accessible from settings and by shortcut. The visibility mask retains its positions.

Forecast06 incorporates three Day08 records and a brand of availability. The weather92 cache incorporates the maximum and minimum daily index 0. Indexes 1 to 3 retain the prognosis. Synchronize again after updating or returning to an earlier version. Update restarts current counters. Network preferences are still stored on the device. Avoid sharing flash dumps.

## Tarot and customization

Arcana.h contains 22 illustrations of 152 × 152 to one bit (63,536 bytes in total), titles and readings. Plugins/modules/Tarot.cpp draws the gallery. The daily card uses the calendar day number multiplied by seven plus three, module 22. Each card appears once per cycle. The watch face occupies index 12 and the application is 16. The visibility of Tarot reuses the WiFi 15 bit, now inside settings. If you have hidden WiFi previously, enable Tarot in Visible Menu.

Style.h defines a record of 31 bytes. It includes menu order, options for watch face, watch face, letter and shortcuts. Studio.h serves the local editor without external dependencies. The portal exposes GET /style, GET /data and POST /save. The configuration is encoded with letters and validated before applying it when closing the portal. The look08 key retains customization in alter02. The watch face and shortcuts are recovered from state and prefs03. To return to a previous version, select a watch face and shortcuts that exist in it first.

The optional stripe uses a temporary monochrome canvas of 5,000 bytes. If the reserve fails, the watch face is shown without a strip. The 22 selections, 20 styles per watch face, navigation, change of order and re-establishment in local tests were tested. Check the portal from the phone and physical screen.

## Forecast

The HTTPS query to [Open-Meteo](https://open-meteo.com/en/docs) use timezone=auto and forecast_days=4. Daily fields are temperature_2m_min, temperature_2m_max, weather_code and precipitation_probability_max. Index 0 corresponds to today. Indexes 1 to 3 are saved. Finite numbers, ranges and temperature order are checked. An incomplete forecast leaves the current conditions available. The dates are calculated from the local download date and indicated if the day has passed. There are no periodic downloads in the background.

## Verification

Compiled for Watchy and tested navigation, visibility, submenus return, timer repeat, pulse interruption, date change and JSON analysis with test data. [Displays](Pantallas.png) displays the firmware rendering with simulated values. AltirOS.html is an independent implementation with example weather.

The device still has to check the actual data of the following synchronization, the effective preservation of preferences and pets, the physical response of buttons and vibration, the battery life and the readability of the electronic ink.

## Build a package

[Build setup](README.md#installation) · [Release history](CHANGELOG.md) · [Roadmap](AltirOS-Hoja-de-ruta-y-plugins.md) · [Locale selection](AltirOS/src/Locale99.h)

```sh
python3 SDK/altiro.py compilar SDK/brisa.json
```

Inspect [the source](SDK/brisa.json) and load [the resulting file](SDK/brisa.altiro) in the simulator. Test Brisa and Ritmo separately. Keep the ID and increment the version for updates. Use a different ID to install a fork alongside the original.
