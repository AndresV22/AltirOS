# AltirOS 0.9.10-alpha.3 for Watchy v2.0

**English** | [Español](LEEME.es.md)

**Experimental release.** For the physical watch, install the firmware before trying [Vasos](../SDK/vasos.altiro). Vasos 1.1.0 includes the hidratacion watch face. Change the daily goal under Settings → Plugins → vasos-berry → Settings. Open AltirOS.html and choose **Create app → Vasos** to try the example offline.

This folder contains the watch program. To install it for the first time, follow the [installation guide for Arduino IDE and its libraries](../README.md#installation). Uploading replaces the program on the watch.

## Language on startup

The watch starts in English if you do not have a saved preference. Hold OK on the watch face, tap ↑ from the first row of **Settings** and press OK on **Language**. To follow this guide, choose **Español** also in AltirOS.html. The WiFi panel of the phone uses the language of the watch.

## Arduino IDE Configuration

Open [AltirOS.ino](AltirOS.ino) with the `src` folder beside it. Use the **esp32 by Espressif Systems 4.0.0** board package.

| Tool Option | Value |
|---|---|
| Board | Watchy |
| Board Revision | Watchy v2.0 |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| Upload Speed | 115200 |
| Erase All Flash Before Sketch Upload | Disabled |
| Port | The one that appears when connecting the watch with a USB data cable |

Click **Verify** and then **Upload**. Keep the watch connected until the upload finishes. When updating AltirOS with the same partition layout, disable full flash erase to preserve settings and plugins.

## When the watch is turned on

In this version, **Settings → Plugins** allows you to activate multiple watch faces. In **Menu → Faces**, browse them with arrows and confirm with **OK**. You can try the optional package [Brisa](../SDK/brisa.altiro) from the [phone plugin manager](../Manual.md#manage-plugins-on-the-watch).

In a new installation, Cumbre is the initial watch face. Hold **OK** to open settings. In **Plugins** you can activate Mascota, Astro, Tarot and 18 SEP. If the watch restarts repeatedly, hold the two buttons on the left when booting to enter safe mode.

[User Manual](../Manual.md) · [Recovery](../Manual.md#recovery) · [Changes by version](../CHANGELOG.md)

The [Optional SDK](../SDK/README.md) allows you to create plugins on your computer. To test the example, install [Brisa](../SDK/brisa.altiro) from the phone.

To create a watch face with a photo, open AltirOS.html and press **Open Studio**. All four independent indicators require firmware beta 1 or later. [Studio Manual](../Manual.md#altiros-studio).

To use Órbita, Selene and the new Studio layers, check that Settings → System shows 0.9.10-alpha.3. Open [the Studio manual](../Manual.md#altiros-studio) to configure the layers.

Version 0.9.10-alpha.3 retains existing packages and settings. To save changes, open http://192.168.4.1/ in the full browser on your phone.

Since beta 2, the watch migrates official packages installed to v2.0.0 if there is temporary space. Check the versions in Settings → Plugins. Keep Huge APP and keep full flash erase disabled. If you have already deleted a package, the migration does not reinstall it.

[Local portal](http://192.168.4.1/) · [Technical guide](../Documentacion-tecnica.md)
