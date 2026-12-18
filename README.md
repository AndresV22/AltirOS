# AltirOS 0.9.10-alpha.3

**English** | [Español](README.es.md)

**Experimental release.** For the physical watch, install the firmware before trying [Vasos](SDK/vasos.altiro). Vasos 1.1.0 includes the hidratacion watch face. Change the daily goal under Settings → Plugins → vasos-berry → Settings. Open AltirOS.html and choose **Create app → Vasos** to try the example offline. [Developer guide](SDK/API10.md).

AltirOS is a bilingual operating system for Watchy. Use four buttons to switch faces, check the weather, count steps, set alarms and care for a virtual pet. The e-paper display keeps the image visible while the watch sleeps.

**English is the default.** On the watch, hold OK to open Settings, press Up once to reach Language and press OK to switch. In the simulator, use the language button at the top.

**To switch to Spanish**, hold OK on the watch face, press ↑ once to reach **Language** and confirm with OK. In the simulator, select **Español** next to **Open Studio**. The watch and browser remember their choices separately. The Spanish guide uses Spanish menu names.

![Nine watch faces of AltirOS, from Minimal to Activity](Esferas.png)

This **release candidate** targets Watchy v2.0. Try the simulator first to explore the interface. Install the firmware from a computer once per release. After that you can add watch faces and apps from your phone.

[Installation](#installation) · [User Manual](Manual.md) · [History of changes](CHANGELOG.md)

## Try it without a watch

1. In GitHub, tap **Code → Download ZIP** and decompress the file on your computer.
2. Open **AltirOS.html** with Chrome or Safari. Works without installing programs.
3. Select **Español** to follow the Spanish menu names or keep English for this guide. You will see Cumbre. Enable optional apps under Settings → Plugins.
4. Press **Enter** to open the menu, **↑** or **↓** to move and **Esc** to come back. You can also click on the buttons on the watch.

In **Tests** you can move the time forward, change the battery and try a watch face. The simulator data is an example. Changes stay in your browser.

## Installation

This version is ready for **Watchy v2.0 with ESP32-PICO-D4**, 4 MB memory, 200 × 200 display and accelerometer BMA423. Check the model before continuing. The installation replaces the current firmware. Keep a copy if you want it back.

You need a USB data cable and [Arduino IDE](https://www.arduino.cc/en/software), the program that uploads AltirOS to the watch. Download the complete project using **Code → Download ZIP** and extract it. If Arduino IDE already has the versions below, skip to step 3.

### 1. Arduino IDE preparation

Open **Preferences** or **Settings**. In **Additional Boards Manager URLs** add this address without deleting the ones you already have.

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

In **Boards Manager** search **esp32 by Espressif Systems** and install version **4.0.0**. So Arduino will recognize the Watchy model.

### 2. Install libraries

In **Library Manager** search and install separately **GxEPD2**, **Adafruit GFX Library**, **Time** by Paul Stoffregen, **DS3232RTC** and **Rtc_Pcf8563**. Accept the dependencies offered by Arduino. AltirOS includes its own Watchy controllers.

### 3. Connect and set the watch

Open [AltirOS/AltirOS.ino](AltirOS/AltirOS.ino) from the extracted folder. Keep the `src` folder beside the sketch. Connect the watch and check **Tools / Herramientas**.

| Option | What to choose |
|---|---|
| Board | esp32 → Watchy |
| Board Revision | Watchy v2.0 |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| Upload Speed | 115200 |
| Erase All Flash Before Sketch Upload | **Disabled** to keep the data |
| Port | The port that appears when connecting the watch |

If the charging light is turned on and the port still doesn't appear, try another data cable and connect the watch directly to the computer.

### 4. Send AltirOS

Click **✓ Verify** and wait for compilation to finish. If it succeeds with only the Rtc_Pcf8563 AVR compatibility warning, continue. Click **→ Upload** and leave the cable connected until Arduino confirms completion. The watch restarts. Check the version in **Settings → System**.

## First steps

To restart or power off, open [Settings → Power](Manual.md#power-and-buttons). Press OK to wake the watch.

| Button | Function |
|---|---|
| Top left | Back |
| Lower left | Menu and OK. Keep it pressed from the watch face to open settings |
| Top right | Up |
| Lower right | Down |

The time updates once per minute. The stopwatch shows hundredths when you check the time, record a split or pause it. To conserve battery power, the display stays still between button presses.

![stopwatch with hundredths, day temperatures and watch face Cumbre](Novedades.png)

**Time and weather.** Open **Settings → WiFi → Set up**. Press Up to show the QR code and scan it with your phone. Stay connected even without internet access. Open [the watch panel](http://192.168.4.1/), save your network and city, close the panel with Back on the watch and select Sync. If the network is already saved, its name and location appear. Leave the password blank to keep it.

## Watch faces and applications

A plugin is an `.altiro` file that adds one or more faces or apps. Several faces can stay enabled. For example, if you already have Estado installed and enable both Estado and Cumbre, both appear in **Menu → Faces**. Use the arrows to compare previews and press **OK** to select your home face.

For a vibration on the hour, open **Settings → Hourly chime**. It is off by default. Enable it all day or [choose the hours](Manual.md#hourly-chime-and-memory).

The five factory packages are already included. To activate one, hold **OK** from the watch face, open **Plugins**, find the name with the arrows and confirm **Enable**. Choose the watch face you want to use in **Menu → Faces**.

## Five factory plugins

When you turn the watch on for the first time, you'll see **Cumbre**. If you've already used another external watch face, that choice is respected. The other four applications are installed and disabled. You can use them without downloading anything on the phone.

| File to Reinstall | Initial State | What's included |
|---|---|---|
| [Cumbre](Plugins/Cumbre.altiro) | Assets | Mountain face with steps and daily goal |
| [Mascota](Plugins/Mascota.altiro) | Disabled | Pet care and the Mascota and Pixel faces, sharing one pet |
| [Astro](Plugins/Astro.altiro) | Disabled | Astronomy and watch face Lunar |
| [18 SEP](Plugins/18SEP.altiro) | Disabled | Countdown and watch face with Chilean flag |
| [Tarot](Plugins/Tarot.altiro) | Disabled | Gallery of 22 cards and watch face Tarot |

## Install a plugin from your phone

1. Download the file `.altiro` on the phone while you have the Internet. In GitHub, open the file and press the download button.
2. Open **Settings → WiFi → Set up** on the watch. Press **Up** and scan the QR. Choose to stay connected even if the phone warns that the network lacks the Internet.
3. Open [plugin manager](http://192.168.4.1/plugins) in Chrome or Safari. If the automatic network window prevents selecting files, close it and use the browser.
4. Select the file, tap **Review package**, check permissions and confirm. When “Changes saved” appears, return to the password screen and press **Back** to close the network.
5. Search for apps in the menu and watch faces in **Faces**. From **Settings → Plugins** you can activate, disable, or delete each package. Deactivating it keeps its files. Removing it frees up space.

[Management and problem-solving](Manual.md#manage-plugins-on-the-watch)

### Design a face without coding

Download the project and open [AltirOS.html](AltirOS.html) in your browser. Press **Open Studio**. You can drag the time, place a background photo and add indicators. Choose **Try on virtual watch** to see the watch face in the simulator. **Export .altiro** saves the file you can install from your phone. [Step by step guide](Manual.md#altiros-studio).

Press **New analog face** to start with hands or add the **Analog clock** layer to your design. [Órbita](Plugins/Orbita.altiro) combines hands, date, battery and moon phase. Move each element from the layer list.

![Órbita with three positions of the hands and phases of the Moon](Orbita.png)

Test [Selene](Plugins/Selene.altiro) in **Open Studio → Import .altiro**. Change the test date and see how the lunar phase, the illuminated percentage and the bar vary. To install the new elements on the watch, use the 0.9.10-alpha.3 firmware.

![Selene with the waxing, full and waning moon](Selene.png)

### Create your own plugin

To try an example, install [Brisa](SDK/brisa.altiro) from your phone and choose **Brisa** in Faces. Open **Ritmo** from the menu to see your step goal and the percentage of the day elapsed. The [SDK guide](SDK/README.md) explains how to edit a template and turn it into an installable file.

### Update from previous version

To move to 0.9.10-alpha.3, preserve **Huge APP** and leave **Erase All Flash Before Sketch Upload** in **Disabled**. You don't need to reinstall your packages. When you open the WiFi panel again, you will see the language chosen on the watch.

Test [Brisa 1.1.0](SDK/brisa.altiro) to see how a watch face and an application change their texts when they change language. To view the Contador, Panel or Principal labels in both languages, install version 1.1.0 of each package from the downloads below. Old packages that offer a single text retain it. In Studio you can add a second Spanish version to each free text layer.

### Optional Downloads

| Package | What's added |
|---|---|
| [Contador](Plugins/Contador.altiro) and [Panel](Plugins/Panel.altiro) | Manual counter and activity panel, time and battery |
| [Principal](Plugins/Principal.altiro) and [Clásica](Plugins/Clasica.altiro) | Digital seven-segment faces |

Experimental examples were removed from the downloads. If you have already installed them, you can keep them or remove them from Settings → Plugins.

## If the watch restarts

If **Damaged index** appears, avoid erasing memory. The watch blocks changes to protect plugins. Refer to [recovery guide](Manual.md#recovery).

Hold **Back and OK**, the two left buttons, while the watch starts. Safe mode shows the time and lets you inspect plugins without running them. To resume normal operation, open **Settings → System**, press Up twice and open **Recovery**.

**Factory reset** deletes personal data and added plugins, and retrieves the original five packages in standard installation. To solve a problem with a watch face, try first to disable it from Settings → Plugins.

[See Recovery Options](Manual.md#recovery)

## More information

- [Code review](INFORME-REVISION-0.9.9.md)

- [User Manual](Manual.md) · Buttons, functions and troubleshooting.
- [Sketch notes](AltirOS/LEEME.md) · Upload checklist and first boot.
- [Technical documentation](Documentacion-tecnica.md) · Architecture, compilation, storage and testing.
- [Format of the watch faces](Plugins/Formato.md) · How to create a file `.altiro`.
- [History of changes](CHANGELOG.md) and [road map](AltirOS-Hoja-de-ruta-y-plugins.md).

## Licence

The original AltirOS code is published under the [MIT license](LICENSE). Third party components retain their own notices and conditions. Refer to [SQIMF license](AltirOS/LICENSE), [Berry license](AltirOS/src/berry/LICENSE), [bosch controllers](AltirOS/src/bosch/) and the attribution of [display](AltirOS/src/Display.h). The images in this guide were generated with test data.
