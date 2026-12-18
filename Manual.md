# AltirOS 0.9.10-alpha.3 · User Manual

**English** | [Español](Manual.es.md)

## Create an app

Open AltirOS.html in a browser and choose **Create app**. Start with the counter or choose **Vasos**. Try the arrows, save with OK and press Back to reopen with the saved value. Test values last for the session. Export uses the initial value.

Choose an element and click Add. Drag it on the canvas to change its coordinates. Edit text, scale and button actions in the Berry code. The preview follows the selected language. A drawing with computed coordinates is positioned in code.

Enter a short lowercase ID. Use a unique name for each component. **Add watch face** attaches up to 3 compatible faces exported from Studio. Choose **Export .altiro**. Under Tests load the package and open the app from the watch menu. Its faces appear in the face selector. To update an installed package, import it, retain its identifiers and component order and increase its version.

## Test Vasos on the watch

Transfer [Vasos](SDK/vasos.altiro) to your phone. Install it in the WiFi panel under Plugins. Enable the package vasos-berry if necessary. Open vasos from the watch menu. The bar shows your progress toward the daily goal. Up and Down change the count between 0 and 63. Press OK to save, then Back to exit. Reopen the app to check the value. Exit without pressing OK to discard changes. The default goal is 8. Daily reset is on by default.

1. Upload firmware 0.9.10-alpha.3 first. Install Vasos 1.1.0 over 1.0.0 to keep the saved count.
2. Open Settings → Plugins → vasos-berry. Press OK and choose Settings. Set the goal from 1 to 63 with the arrows. Press OK, choose daily reset on or off and press OK to save.
3. Under Watch faces select hidratacion. Save a glass in vasos and return home. The ratio and progress bar use the saved count. A check mark appears at the goal. Daily reset takes effect the first time the watch reads the package on a later local date.

In Create app → Vasos, change the count and press OK. Click hidratacion to preview it or Create watch face to add a design. Choose App value, App goal, Value / goal, App progress bar or Dynamic text. Try `{count} / {goal}`. For an image select Show when goal is reached. Choose Save to app, increase the version for updates and export the package. An initial goal of 0 disables the goal settings. Installed preferences take priority over defaults in updates.

From the watch face, tap **OK** to open the menu or hold it pressed to enter settings. Use the buttons on the right to move and the top left to return.

[Install AltirOS](README.md#installation) · [Configure WiFi and Weather](#phone-setup) · [Manage plugins](#manage-plugins-on-the-watch) · [Recovery](#recovery)

## Change language

On first startup, 0.9.10-alpha.3 uses English unless a language has already been saved. The Spanish edition of this manual uses the Spanish menu names.

1. From the watch face, hold **OK** (lower left) to open **Settings**.
2. From the first row tap **↑** once. The last row is **Language**.
3. Press **OK**. You will see **Idioma** and **Español**. Press **Back** to return. Repeat these steps to switch back to English.

The watch remembers the language when it restarts. The WiFi panel follows the watch when it opens again. In **AltirOS.html**, use **Español** or **English** at the top of the simulator or inside Studio. The change is applied without closing the design. The browser saves your preference for that file if local storage is allowed. When moving HTML or changing browser it may be necessary to choose the language again.

In English, Friday, September 18th appears as **FRI SEP 18** or **09/18**. In Spanish it is shown as **VIE 18 SEP** or **18/09**. The calendar starts on Monday in both languages. The language change retains the 12 or 24 hour format, time zone and date formats explicitly chosen in Studio.

## Install from the phone

In the phone browser, open [Plugins](http://192.168.4.1/plugins) and click **Review package**. If you already have the same version or a later version, the panel shows which one is installed. To retain two Studio designs, export the second with another identifier. To replace one, it retains its identifier and increases its version.

If the panel detects a damaged file, download it again or expose it again. The watch checks the official modules upon receipt. Wait for the confirmation message before disconnecting. If the browser prevents saving, open [the local panel](http://192.168.4.1/) directly in Chrome or Safari and reload the page.

## Power and buttons

Open **Settings → Power**, just before Plugins. Alternatively, hold **Back + Up + Down** for 3 seconds outside the portal and button test. Use the arrows to select Restart or Power off and press OK. Confirmation starts on Cancel. Press an arrow to select Confirm, then OK. Back cancels.

Power off uses deep sleep. Press OK to wake the watch. The e-paper display retains the message and the battery remains connected. Alarms will not sound while the watch is off. Both actions clear active stopwatches, timers and snoozes. Saved settings are retained.

In **Settings → Tests → Buttons**, the fill indicates a press and clears on release after the screen refreshes. The counter remembers the 4 buttons tested. Hold Back to exit.

The watch checks the language setting immediately after writing it. A failure displays an error and restores the previous language. Keep Huge APP and disable full flash erase during updates. Studio stores its own language preference in the browser.

## Navigation

| Button | From the watch face | Inside the menu |
|---|---|---|
| Top left | System | Back |
| Top right | watch faces | Prev |
| Lower left | Applications | OK |
| Lower right | Configurable shortcut in Settings → Down | Next |

Hold OK about 0.65 s to open settings and hold back to return to start. Keep both arrows for three seconds to see the credits. For a short press, release the button and wait until the screen refresh ends.

- **Applications.** The arrows run the menu in rows. From the first icon, Up leads to the last. The number of pages depends on the visible applications.
- **Settings → WiFi, Tests and System.** From the first setting, press Up once for Language, twice for System, three times for Tests or four times for WiFi. Tests lets you check all four buttons and vibration. System displays diagnostics. Back returns to the setting you opened.
- **watch faces.** The arrows show a preview. OK applies the design and Back cancels. With the five active factory packages there are thirteen designs.
- **sets.** The arrows select the row and OK changes the value. There are 12 and 24 hour formats, light or dark theme, muted vibration, short, double or long, and three configurable accesses. The full screen refresh is made after 5, 15, 30 or 60 minute changes in the watch face. The initial option is 30. If there was already a saved interval it is respected. To move from 15 to 30, open Settings → screen refresh and press OK once. It does not generate additional frames.
- **Settings → Date and time.** Adjust year, month, day, time from 0 to 23 and minutes. Only the last OK writes in the RTC. The lunar calculus uses the last lag saved with the weather or, failing that, the configured one. Unconfigured uses UTC−3.
- **Mascota.** Feed and clean up once a day. Only the active breed ages. It becomes a juvenile after 3 days and an adult after 7 days. Four consecutive days without food or cleaning cause death. Name and Adopt accept up to five letters, including Ñ. Choose a letter with the arrows and confirm with OK. Press OK on the end option to save. Back deletes a letter or cancels if the name is empty.
- **Sleep.** The face updates at each minute change. WiFi and its portal stay open until you exit. Other screens return home after two minutes without a button press. The watch sleeps between events.

## Application Menu

![Examples with simulated data](Pantallas.png)

The table shows the order with the four modules activated. The factory configuration shows only the nine basic applications.

| Page | Left | Centre | Right |
|---|---|---|---|
| 1 · first row | watch faces | Alarms | Chrono |
| 1 · second row | Timer | Calendar | Astro |
| 1 · third row | Activity | weather | Mascota |
| 2 · first row | 18 SEP | Battery | Tarot |
| 2 · second row | settings | | |

18 SEP shows the missing days for the Patriotic Feasts. Look for the Chilean flag. To recover hidden applications enter Settings → Visible menu.

## Phone setup

If the network and the city are already saved, open **Settings → WiFi → Sync**. To set the watch for the first time or change that data, follow these steps.

![WiFi setup](WiFi.png)

1. **On the watch**, open **Settings → WiFi → Set up**. Click Up to show the QR. Each session generates a new 12-character key.
2. **On the phone**, scan the QR and agree to remain connected to the AltirOS network even if the notice that there is no Internet appears. If the connection fails, forget the previous network and re-scan the QR. Open [the local panel](http://192.168.4.1/) in the browser.
3. **In the panel**, enter the name and password of your 2.4 GHz network. If already saved, leave the password empty to keep it. Write the name of the Chilean city or choose it from the suggestions. For a location outside Chile or if there are several cities with the same name, open **Coordinates and time zone**. Latitude and longitude take precedence over search by name.
4. **On the phone**, tap **Save to watch** and wait for confirmation. The watch will check the connection when syncing. **On the watch**, tap Back to exit the QR and press it again from the key screen to close the temporary network.
5. Choose Sync and press OK. “Syncing” appears before WiFi starts. The watch requests UTC time over NTP and weather over HTTPS. This can take more than ten seconds. Buttons are unavailable during synchronization. After checking the internal clock, the watch shows “Synced” with the time and date. If an error occurs, OK retries and Back returns to the previous menu. Sync again when daylight saving time changes.
6. In weather consult temperature, maximum and minimum of the day, thermal sensation and humidity. If the data is from yesterday or the extremes are missing, press OK to update. Down shows the wind. From the first screen, Up opens the forecast. The foot shows the date and time of download. OK update weather and time. If the network fails, the previous reading is retained for the same configuration. Replacing the profile removes weather cache.

### Forecast offline

Synchronize once to renew the prognosis. Press OK on weather or open Settings → WiFi → Sync. In weather, tap Up to see the three days following the download. Down below it goes back to the current conditions.

Each row indicates day and month, minimum and maximum in °C, state of the sky and maximum probability of precipitation during the day. For example, "9.22 C" indicates a minimum of 9 °C and a maximum of 22 °C. The percentage is a probability, not a quantity of water. The data are estimates of [Open-Meteo](https://open-meteo.com/en/docs).

The watch retains the data when turning off WiFi. If "Unupdated" appears, check the dates and press OK to renew. If "No Prognosis" appears, the last response did not contain three full days. You can continue to see the current conditions.

### Check the time

From "Synchronized" tap OK or enter directly into WiFi → See seconds. Each short press of OK reads again the time of the internal clock, including seconds, without opening WiFi. The electronic ink screen retains the last reading until the next press or return to the start. Visual update introduces a small delay. Back back to WiFi or weather according to origin.

### Passwords

The QR is generated on the watch and contains the name of the temporary network and its key. Avoid sharing a code photo while the network is still open. Show and hide QR keeps the same key. The simulator QR is only used to test the interface.

The portal key is generated by logging in each session. Version 0.6.2 removes the fixed key from the 0.6.1 when starting. The domestic WiFi profile is preserved and not included in the ZIP. To share the code use the ZIP of the project and avoid distributing copies of the flash memory of the watch.

The portal opens only on request. The form uses HTTP on the password-protected temporary network. The board stores the password in local preferences without additional encryption by AltirOS. It never appears on the face or in the source code. During sync, the ESP32 queries pool.ntp.org or time.google.com and sends coordinates to [Open-Meteo](https://open-meteo.com/en/docs) over HTTPS with certificate validation. The firmware includes approximate coordinates for 26 cities, including Villarrica. For other locations it sends the city name to [Open-Meteo geocoding](https://open-meteo.com/en/docs/geocoding-api) during sync. It checks the first five results for a matching Chilean location and saves coordinates only for a unique match. If “Check city or coordinates” appears, correct the name or enter coordinates manually. Open-Meteo receives neither your network name nor your password. Weather readings are model estimates. The watch retrieves them during manual sync and displays the last saved download. Data come from [Open-Meteo](https://open-meteo.com/) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). AltirOS rounds the values and translates weather codes.

### If the form loads slowly

Check that the phone is still connected to AltirOS, even if it warns that there is no internet. Use the full HTTP address, without HTTPS, from the address bar. If you use a VPN that prevents local connections, it allows access to the local network. To restart the portal press Back and reset to Configure.

### If synchronization fails

- "Check the network and key" indicates that the connection could not be established. Repeat Configure and check that the network is 2.4 GHz.
- "Check the internal clock" indicates that the time could not be confirmed in the RTC. Check the system readout and retry.
- "No NTP response" indicates synchronization failed. The time of the RTC is retained and the HTTPS query is omitted.
- "Time only" indicates that NTP worked and the weather failed. The fallback UTC offset indicated in the form was applied. Check the local time lag.
- "Upcoming alert" indicates that an alarm or timer could go off during the connection. Retry after the warning.
- In the simulator, WiFi and weather play the steps with local example data. OK simulates the save and Back closes the portal. Do not enter real passwords into the simulator.

## Time Functions

The screen keeps the last reading. To consult a running counter, tap Up. When you go out with Back or back to the start by inactivity, the counters are still running. You can assign these three tools to settings shortcuts.

### Alarms

Use the arrows to select one of eight alarms. Press OK to edit the hour (24-hour format), minutes, repeat schedule and status. The arrows adjust each field and OK advances. In the last field, enable the alarm and press OK to save. Back moves to the previous field or cancels from the hour field.

Choose once, daily, weekdays, weekends or a specific day of the week. A one-time alarm turns itself off after ringing. Set it for a future minute. Both alarms and the hourly chime depend on the correct date and time.

The alarm vibrates three times with long pulses. Press any button to see the pending alarm numbers. OK snoozes them for five minutes from that press. Back dismisses them. If you return home without choosing, the alert remains pending. Editing and saving an alarm cancels its snooze.

### Stopwatch

The stopwatch and its splits show hours, minutes, seconds and hundredths. For example, `00:01:15:45` means one minute, 15 seconds and 45 hundredths. The display stays still between checks. The last two digits indicate display resolution. Accuracy after deep sleep still needs measurement.


OK starts, pauses or resumes timing. While running, Down saves the elapsed time as a split. The eight latest splits are kept, newest in position 1. While paused, Up cycles through splits and Down clears elapsed time and splits. Both the elapsed time and splits include whole seconds followed by hundredths.

### Timer

With the timer stopped, press Down. Up increases the value and Down decreases it. Press OK to advance through hours, minutes and seconds. The last OK saves a duration between 00:00:01 and 99:59:59. Back returns to the previous field or cancels from hours. Press OK again to start. OK also pauses or resumes. While paused, Down edits the remaining time and Up restores the saved duration.

At the end you will feel three pairs of short pulses, separated by half a second between pairs. Any button stops the warning, even in pauses. That pulsation just silences the warning. If Timer is open, when the notice is finished or muted, "Finished" and "OK repeat" appear. Press OK to start another one with the same duration. If you are on another screen, open Timer to repeat.

### Hourly chime and memory

Hold **OK** and open **Settings → Hourly chime**. The signal emits a short pulse at the hour.

1. With arrows choose **Off** (initial value), **All day** or **Scheduled**. Press **OK**.
2. If you chose **Scheduled**, adjust the first hour with the arrows and press **OK**. Repeat with the last hour to save. **Back** cancels editing.

The initial interval includes 08:00 and 21:00. 22 to 02 sounds at 22, 23, 00, 01 and 02. If the two hours match, it only rings once a day. State indicator S means that the function is enabled, even outside the chosen schedule.

Warnings work even if the vibration of the buttons is off. If they match, the alarm pattern prevails, then the timer pattern and finally the time pattern.

The flash memory retains alarms, chosen duration and hourly chime. Running timers, splits and snoozes survive deep sleep, but are lost by restarting or cutting off the power supply. In the simulator, check the last warning in Tests. Use +1 second, +1 min or +1 hour to move forward. Changing the date with the day buttons keeps the time remaining.

## Calendar, activity and battery

- In Calendar, use Up and Down to change the month between 2000 and 2099. OK returns to the current month. The week starts on Monday. Today stands out in black on the clear topic. ISO week corresponds to today.
- Select Activity in Faces. Hold OK to open Settings. The default step goal is 8,000 and step length defaults to 75 cm. Measure ten normal steps and divide the distance in centimeters by ten. OK cycles from 40 to 120 cm in five-centimeter increments.
- In Weight in kg press OK. The first arrow proposes 70 kg to start editing. Adjust the value with the arrows and confirm with OK. Back off. No saved weight shows "-- kcal". The weight is left on the device. The simulator has independent settings.
- Distance equals steps multiplied by step length. Active walking calories use a coefficient of 2.4 J/kg/m, based on the average net cost for young adults in [this review](https://pubmed.ncbi.nlm.nih.gov/31292471/). Actual expenditure varies with pace, slope and individual differences. The estimate excludes resting energy expenditure.
- In Activity, press OK to switch between today and the last seven days. The dashed line marks the goal. A dash indicates a day with no readings. The sensor counts steps between wake-ups. The watch separates days at midnight and saves hourly snapshots to flash. Restarting may lose data since the latest snapshot.
- The Battery chart covers 24 hours with one sample per hour. The watch estimates battery life after at least six consecutive hours and a drop of five percentage points. Voltage, USB charging and the voltage divider on clone boards affect the estimate. The low battery alert starts off. Set the threshold in 5% increments up to 30%. It vibrates once and resets when the charge rises five points above the threshold.
- Minimal and Activity show ALM for alarms, CRO for stopwatch, TMR for timer and BAT! for low battery. Settings → Visible menu allows to hide applications. settings is always accessible. The shortcuts are still working.
- The Watchy Bosch driver is included in src/bosch. In the simulator, Tests uses example data that you can change.

## Customise from Phone

1. Hold OK and open WiFi → Set up. Connect to the watch's temporary network using the top key or QR. From the QR press Back once to return to the key.
2. In Chrome or Safari, outside the automatic WiFi window, open [the design panel](http://192.168.4.1/estilo) or click Customize on the main page. Use the full browser if your phone connection wizard does not execute JavaScript. You don't need to set up the home network to edit the design.
3. Select a watch face. Set contrast, normal or bold text and an optional bottom strip with battery, steps, saved weather or lunar lighting. Bold affects compatible digital text, without altering drawings or hands. Switch between watch faces to edit others. The last selected is active.
4. If you activated Tarot, choose a fixed or daily card. Then, assign the three shortcuts and move the applications with Up and Down. To recover the initial values press Reset design and shortcuts. This action preserves pets, alarms, WiFi and menu visibility.
5. Press Save Customization. Wait for confirmation and press Back from the key on the watch. When closing the network, the changes apply. Go back to the watch face to see them.

In AltirOS.html searches for Customisation at the end of settings. Save the changes with the button in that section. The simulation is local and independent of the watch.

## Watch faces selector

In Menu → Faces, arrows run through seven basic designs, watch faces of active applications, and independent watch faces enabled. EXT identifies those that depend on a file. OK confirms the design. If reading fails, choose Minimal and check Files.

## Five factory plugins

When you turn the watch on for the first time, you'll see **Cumbre**. If you've already used another external watch face, that choice is respected. The other four applications are installed and disabled. You can use them without downloading anything on the phone.

| File to Reinstall | Initial State | What's included |
|---|---|---|
| [Cumbre](Plugins/Cumbre.altiro) | Assets | Mountain face with steps and daily goal |
| [Mascota](Plugins/Mascota.altiro) | Disabled | Pet care and the Mascota and Pixel faces, sharing one pet |
| [Astro](Plugins/Astro.altiro) | Disabled | Astronomy and watch face Lunar |
| [18 SEP](Plugins/18SEP.altiro) | Disabled | Countdown and watch face with Chilean flag |
| [Tarot](Plugins/Tarot.altiro) | Disabled | Gallery of 22 cards and watch face Tarot |

**Enable Mascota.** Hold OK to open Settings. From Format, press Up five times, open Plugins and find mascota with the arrows. Press OK and confirm Enable. Mascota appears in the app menu. In Faces you can choose Mascota or Pixel.

## Manage plugins on the watch

Each file is managed as a drive. Disable a factory application hides your watch faces and pauses the aging of the pet if applicable. Names, care, ages and letter selection are preserved. When reactivating the package, select the watch face you prefer. If you disable or remove a package while using one of its watch faces, Minimal is selected. An independent watch face as Cumbre returns to the last available system watch face.

The catalogue grows according to the space and resources of the watch. On the web, **Customization** and **Plugins** notify you when you get off 64 KiB available. You can continue to install smaller files. If the selected file does not fit, Plugins indicates how much is missing before sending it. To recover space removes packages. An update needs temporary space to save the new version before removing the previous one.

![Watch face information, options and deletion confirmation](GestionPlugins.png)

Open **Settings → Plugins**. From Format, press Up five times and then OK. Find the package with the arrows. Press OK to see its options and use the arrows to select one.

- **Enable** adds the applications to the menu and the watch faces to the selector. You can enable as many as you have installed. The watch face in use is maintained. To change it, open **Menu → Faces**, find the design and press **OK**.
- **Disable** preserves the file and its settings. The app disappears from the menu. If you disable the independent watch face you are using, the watch will return to an integrated watch face. If you turn off another one, the home screen is maintained. The watch faces of deactivated applications are hidden.
- **Delete** opens a confirmation with the package name. The initial selection is Cancel. To delete it, tap Down and then OK. If it was the watch face active, the watch face returns to a watch face available. To recover it you will have to reinstall the file from your phone.

Back allows you to leave unconfirmed. Only external files appear here. If "File Undelete" appears, the package is already out of the catalog but the file can still take up space.

## Install and manage watch faces from the phone

1. Save [Clásica](Plugins/Clasica.altiro) on the phone. If you eliminated [Cumbre](Plugins/Cumbre.altiro). You can reinstall it with the same procedure.
2. On the watch opens **Settings → System** and press Up. If "Uninitialized" or "Available" appears, press OK and wait for "Verified" to appear. If you indicate "Protected", stop and see the Files section.
3. Open **Settings → WiFi → Set up**. Press Up to display the QR code. Join the temporary network and stay connected even if your phone reports no internet access.
4. Open [Manage plugins](http://192.168.4.1/plugins) in Chrome or Safari, outside the automatic WiFi sign-in window. Choose the file and tap **Review package**. Check the identifier, version and permissions. Only install files from known sources. The watch checks file integrity but cannot verify the author’s identity.
5. Confirm and wait for “Changes saved” before closing the network. **Enable** makes the package available. Select your face under **Menu → Faces** on the watch. **Invert tone** reverses the contrast of that face. **Disable** keeps the file. **Remove** deletes it after confirmation.
6. Press Back to close the network and return to the time display. Selecting a built-in face replaces the external face on the home screen. If you change the built-in design from your phone, switch away from the external face or disable it to see the change.

Format 1 supports up to 8 KiB per file. Format 2 supports official modules up to 65,535 bytes. To update, use an upper version with the same identifier and type. The previous version is preserved if validation fails.

## External applications

Download [Contador](Plugins/Contador.altiro) and [Panel](Plugins/Panel.altiro). Follow the installation steps for faces. The portal labels them “App” and enables them on installation. Multiple apps and faces can be enabled, with one face selected for home. Apps appear at the end of the menu in storage slot order. **Disable** hides an app and keeps its data. **Remove** frees its space.

![Example Menu and Applications](Aplicaciones.png)

- **Contador** counts from 0000 to 9999. Up adds and Down subtracts. OK opens settings. Select tone, step size or reset with the arrows. OK changes the selected option. Reset clears the count immediately.
- **Panel** gather time and date, steps and goal, and battery. Change page with arrows or OK. The data is updated when you press buttons. Hold OK to reverse the tone.
- **Back** exits the settings and returns to the application. From the app back to the menu. Two minutes without presses return the watch to the watch face.

The tone and step are stored in the watch. Counting survives deep sleep, but is lost by restarting, reprogramming, or reinstalling. The migration of the catalogue is one-way. Previous versions can show outdated information. Save your files before you change versions.

## Cumbre · First watch face .altiro

Open **Menu → Faces** and search **Cumbre**. Confirm with OK. At the foot of the landscape you will see the steps of the day, the goal and a progress bar. You can reverse the tone from the Plugins website.

![Cumbre on clear, dark subject and preview](Cumbre.png)

Cumbre is installed automatically in the file memory. You can remove it and reinstall it from the phone. [View Format](Plugins/Formato.md).

## Tarot

![Tarot examples and customization](Tarot.png)

Enable tarot in Settings → Plugins. Press OK from home and find the card icon for Tarot. Press OK to open it and browse the 22 major arcana with the arrows. OK opens a reading with questions for reflection. Use the arrows to browse three actions and press OK to confirm.

- **Pin card** keeps the chosen illustration on the Tarot face until you change modes.
- **Daily card** enables a 22-day cycle based on the watch date. Restarting preserves the card of the day.
- **View art** returns to the illustration. Back also returns to the illustration. Press Back again to exit Tarot.

From watch faces you can go back to Tarot while retaining the previous mode. [See the 22 drawings](Arcanos.png). The iconography takes as reference the [Tarot of Marseilles of Camoin and Jodorowsky](https://fr.camoin.com/tarot/Tarot-Marseille-Camoin-Jodorowsky.html). The XIII uses a sickle and spikes and the XV a winged goat.

## Update of official packages

Since beta 2, when booting, the watch updates previous versions of official packages installed when there is enough space and the file system is verified. Choose Settings → Plugins to consult their versions. Official packages migrated show v2.0.0.

Pet preferences, astronomy, tarot, configuration and selected watch face are kept in the same records. Third party files are preserved. A deleted plugin remains deleted. If an installation requires more space, it releases optional files and restarts. You can manually install v2.0.0 packages from your phone. If you customized an old Cumbre and kept its identifier, the watch retains that copy. To use both designs, first save your version with another identifier in Studio and check that it works before removing the previous one.

To modify Cumbre, open your file in Studio. The editor extracts the declarative watch face. Export with another identifier to keep Cumbre and your design. The four official modules use an application format with verified code and have their own design; their screens are modified from the module's source files.

## AltirOS Studio

The steps widget reserves five digits and displays up to 99999. Studio previews that value. The recorded count is unchanged.

Battery, steps, step goal, day progress, temperature, moon illumination and bilingual text layers reserve space on the left. Place the right edge of the frame where you want the text to end. As the step count grows from 6230 to 10000, it expands to the left. If a plugin label has only one version, both languages display it unchanged.

Open the local file [AltirOS.html](AltirOS.html) and click **Open Studio**. The initial design is called **Norte**. Press **New** if you'd rather start with the centered hour. Each square of the canvas represents a pixel of the Watchy 200 × 200.

1. Select a layer from the list or directly on the canvas. Drag it or use arrows to move a pixel. Drag any of the four corners to change their size, keeping the opposite corner fixed. The fonts and icons respect their available scales. The photos retain their proportions by dragging the corners. LCD and Status Panel have fixed size. X measures from the left and Y from the top. **Center** adjusts the horizontal position.
2. In the Hora layer select the format of the watch, 24 hours or 12 hours. To show the suffix choose **12 h with AM/PM**. If you use 12-hour LCD, add **AM / PM** as an independent layer. Pixel allows to change the scale. To add items, choose the type and press **Add**. Texts support printable ASCII characters, without ticdes or ñes.
3. Press **Photo or image** and select a local photo. Studio retains its proportions by importing it and placing it in the background. Adjust the threshold to lighten or darken it and activate dithering to represent gray tones with dots. Select the image layer and in **Image shape** choose **Circle** to trim it. Adjust the zoom and horizontal and vertical position of the photo inside the circle. You can go back to the rectangular shape or reset the crop while editing. Once exported, the image contains the cut pixels. The conversion is done on your device. The monochrome image is included in the file you export.
4. Use **Up** and **Down** to sort the layers. On a dark photo you can set the time text to white. **Undo** recovers recent changes.
5. Add alarm, stopwatch, timer and hourly chime indicators that interest you. The squares under the canvas simulate their states. Only active indicators appear on the watch. The signal indicates it's enabled, even outside of your schedule. The editor's example values are not saved in the watch face.
6. New watch faces have an empty identifier. Write a mandatory unique identifier, for example `mi-reloj`, and a version like `1.0.0`. Use **Try on virtual watch** and come back with **Open Studio**. Export before reloading or closing the tab. The limit is 8192 bytes and 96 layers. A full-screen photo uses 5000 bytes of image.
7. Transfer the file to the phone and install it from **Settings → WiFi → Set up** and the plugin manager. Select it in **Menu → Faces**. To update it retains the identifier and increases the version.

### Create an analog clock face

Press **New analog face** to start with a watch. If you already have a photo or a design, select **Analog clock** and click **Add**. The analog clock is enough to export the watch face. You can also combine it with digital time.

1. Choose a diameter from 32 to 200 pixels. Resizing preserves the center as long as the dial fits on the canvas.
2. Choose 4, 12 or 60 tick marks and thin, classic or counterweighted hands. To show only hands over a picture, choose **No marks** and disable **Circular border**.
3. Move the analog clock to the top of the layer list so its hands pass over other elements. Select underlying layers from the list to move them. Use **Draw in white** on dark backgrounds.
4. Change the preview time to check readability. The hour hand advances with the minutes. The watch refreshes the face once per minute and when you press a button.

![Analog face and moon phases](Orbita.png)

You can open it [Órbita](Plugins/Orbita.altiro) with **Import .altiro** to edit the example. Save your design before closing the tab with **Export .altiro**.

### Configure Items

Select the layer to see its options. The blue guides mark the center and the pink ones align edges or centers with other layers. Keep Alt (Option on Mac) when dragging to move freely or unmark **Alignment guides and snapping**.

| Element | What you can set |
|---|---|
| Date | Choose the order of day, month and year, a short year or a single part of the date. You can combine multiple layers to show the day of the week in another size. |
| Circle | Adjust the diameter from 1 to 200 pixels and choose contour or fill. |
| Lunar phase | Choose hemisphere and scale from 1× to 12×. Each level adds 16 pixels in diameter. From 3× you can see craters and seas. |
| Moon Progress | Shows the illuminated percentage. It increases to the full moon and decreases to the new one. |
| Progress Bar | Choose steps toward the goal, battery, time, day, week, month, year or lunar lighting. The week starts on Monday. Adjust width and height. |
| Today's Steps and Daily Step Target | The first shows what you're walking through in steps and the second, the target chosen in settings. |
| Icon | Choose from 14 symbols. The battery reflects the charge. The others serve as graphic labels. |

**Minutes to midnight**, **Day elapsed** and **Status panel** can be used together. The editor adjusts the scales it offers according to the space that would occupy the longest data. If you exceed the drawing limit, it reduces the size of the large layers that overlap.

To test the design, use **Test date**, **Test time** and the day forward buttons. Check the change from AM to PM at midday and the start of the year as it goes from December 31st to January 1st. The preview uses example values for steps, temperature and battery.

**Import .altiro** opens independent V1 watch faces and extracts a V3 package watch face. Studio saves a separate watch face. When extracting it from a package, give it a new identifier to install next to the original. A reimported image is already turned into black and white. To change the frame load the original photo again.

## Brisa and Ritmo

Install [brisa.altiro](SDK/brisa.altiro) from the phone manager. Choose **Menu → Faces → Brisa** to check the time, date, battery and progress of your goal of steps. Open **Ritmo** in the menu and click Down to move from the daily target to the percentage of the day spent. Press back to get out. In **Settings → Plugins**, the entrance **Brisa** controls both functions.

The [SDK guide](SDK/README.md) includes the editable template.

## Bilingual texts in Studio

Add a **Free text** layer. Enter `STEPS` in **Default text / English** and `PASOS` in **Spanish text (optional)**. Switch languages in Studio to preview each version. Studio reserves space for the longer label. Each variant supports 1–33 printable ASCII characters, excluding ñ and accented letters. If you fill in only the first field, both languages display the same text.

Download [Brisa 1.1.0](SDK/brisa.altiro) to test a compatible watch face and application. Install the package once. Change the language and check the texts of **Brisa** in watch faces and **Ritmo** on the menu. Previous versions of firmware need to be updated before installing bilingual packages.

![Offline astronomy](Astro.png)

The examples Dúo, Estado, Horizonte, Medianoche and Pulso pass to the internal tests. This update retains the copies installed on the watch.

## Astro · Sun and Moon offline

The right box in the second row of the menu is called Astro. Keep the accesses that used to open Luna. The watch face Lunar is still available in watch faces.

Use Up and Down to change your view. OK advances the consultation date one day and retains the view. After seven days, another OK returns to today. Back off. When you open Astro again you always start at the current date. The consultation keeps the watch, alarms and age of your pets intact. After two minutes without touching buttons you return to the watch face.

1. **Moon** shows the disk with the south up, the phase, the illuminated percentage and the full days since the last new moon. The future date uses the same local time.
2. **Sun** show output, set and duration of the day. The thick bar marks the periods on the horizon between midnight and midnight.
3. **Twilight** shows the limits of civil, nautical and astronomical light. Each row indicates when the solar center crosses 6°, 12° or 18° below the horizon, in the morning and in the afternoon.
4. **Local moon** shows output, setting and time on the horizon. The laying can occur before the start of the same day. In that case the bar is divided into two.
5. **Phases** shows the next four main phases since the time consulted. "Crec." and "Meng." correspond to the growing and waning quarters.

The schedules are shown in a 24-hour format. "--:--" indicates that the crossing was not found on the date consulted. The calculus uses an ideal horizon and orbital approaches. Mountains and atmospheric conditions can change what you see. Very short crossings in extreme latitudes can go unnoticed.

**Location.** Without a city, Astro continues to show the Moon and the next phases. To calculate the Sun, twilights and the local Moon, it sets up a city. Astro uses the saved location without turning on the radio and applies the same UTC lag to all dates consulted. Re-synchronize when summer time changes.

In AltirOS.html opens Tests → City for weather and Astro. Type one of the 26 suggestions and tap Use City. The simulator uses the browser lag and weather example data. The Astro.png image illustrates a test with Villarrica.

**Check.** The three phases of December 17, 24, and 30, 2026 in UTC were compared with the [tables of the USNO](https://aa.usno.navy.mil/calculated/moon/phases?year=2026). The differences were approximately 2, 8 and 6 minutes. They are three examples, with no guarantee of accuracy for other dates.

## Diagnosis and testing of battery life

Hold OK to open Settings. From the first row, press Up twice and select System. With the default shortcuts you can also press Back from the face. Use the arrows to browse six pages. Press Back to exit.

| Page | What does it indicate? |
|---|---|
| 1 · Diagnosis | Internal clock, accelerometer, free RAM at that time and program size |
| 2 · Free RAM | Free internal dynamic memory minima recorded when using the portal, making HTTPS requests and drawing |
| 3 · Flash | Program, Huge APP partition margin and capacity assigned to SPIFFS. The 896 KiB are assigned capacity, not measured free space |
| 4 · battery life | Duration of a manual test and initial and final battery readings |
| 5 · Recovery | Safe mode, plugins, cleaning and restoration |
| 6 · Files | State of SPIFFS, useful capacity and prudent margin |

**First check.** The installer automatically prepares a correct partition that is completely empty. In an already verified memory, add the pending packages without replacing the existing ones. If packages are missing, enter Settings → System, tap Up and check Files. If you indicate Available or Uninitialized, press OK to prepare and try again. Don't erase the flash. If you voluntarily deleted a package, the restart respects your choice.
- **Verified** indicates that the test mark was read. When creating it, SPIFFS is reassembled before checking it. OK check the mark without rewriting it.
- **Recovered** indicates that a valid pending mark was completed. The following revision should indicate "Verified".
- **Protected**, **Other partition** or **I/O error** indicate that the test should be stopped. Keep a photo of the message and keep the flash deletion disabled. Integrated functions remain available.
- **Low space** indicates that the estimated margin is less than 8 KiB for a new test.

The prudent margin is calculated by subtracting what is occupied to 75% of the useful capacity reported by SPIFFS, with a minimum of zero. The image values are fictitious. In the simulator you can change the status in Tests → Simulated files.


![Example generated with simulated data](Sistema-ejemplo.png)

**Free RAM.** This page shows the minimum memory available during drawing, use of the web panel and synchronization. Two dashes indicate that a measurement is still missing for this activity.

**Battery life.** Charge the watch and disconnect the USB. Let the voltage stabilize for a few minutes. From the first System page tap Down three times and then OK to start. Go out with the back and use the watch as usual. After 24 hours or the interval you want to compare, go back to the fourth page and press OK to finish before connecting the charger. Save a photo of the result and write down the watch face, screen refresh interval, activity, and syncs.

The result measures a real interval, without extrapolating the duration of a full load. The percentage comes from the voltage and can fluctuate. "Possible recharge" indicates an increase of at least 150 mV over the observed minimum. If it appears, repeat the test to get a clean reference. The ongoing test survives deep sleep, but is lost by restarting or reprogramming. The last completed test that has been saved correctly is retained. OK starts another one when there is no active one.

In the simulator, use Tests to change the percentage and advance the time. Simulated values do not measure ESP32 consumption.

## Recovery

Hold **OK** to open Settings. From Format, press Up twice and select System. From Diagnostics, press Up twice and select Recovery. Use the arrows to choose an action and press OK. Each confirmation starts on **Cancel**. Press Down and OK only if you want to proceed.

![Recovery, confirmations and safe mode on simulated screens](Recuperacion.png)

| Option | What changes |
|---|---|
| Safe mode | Shows the time and pauses plugins until you exit safe mode or restart normally. Files and selections remain intact. |
| Disable all | Disables all external apps and faces. Files remain available for individual reactivation. |
| Restore five | Reinstalls missing factory packages if the build includes the installer. Existing packages remain untouched. Check the current face after restoring Cumbre. |
| Clean up | Counts unreferenced installation files. Confirm to remove only those files. |
| Reset settings | Resets the face, layout, shortcuts, vibration, format and activity preferences. Keeps WiFi, alarms, pets, history and packages. |
| Factory reset | Erases WiFi settings, location, weather, pets, alarms, history, preferences and user plugins. The watch restarts. The standard edition restores Cumbre enabled and the four other packages disabled. |

**If the watch fails to start**, hold both left buttons (Back and OK) during startup. After three consecutive software crashes or watchdog resets, the watch attempts to enter safe mode automatically. Disconnecting the battery may reset this count.

To isolate the fault, open Settings → Plugins and disable the suspect package. Return to Recovery and select Exit safe mode. If “Damaged index” appears, the watch blocks package changes. Avoid erasing flash and record the message for diagnosis.

“No index backup” means the redundant copy is missing. Restart and check Recovery before changing plugins. If the browser reports that the catalog changed, reload Plugins and verify the name and version before retrying.

**Before a factory reset**, save the files you want to reinstall. Two separate confirmations are required. The final **Erase my data** action is irreversible. If you built the lightweight edition without the installer, upload the standard edition to restore factory packages. The simulator changes only its own state.

## Simulator and watch

The simulator works independently in the browser. The initial catalog includes five packages and is reset when reloading. The simulator reproduces the functions with JavaScript and estimates the space. The Browser Tests tab allows you to simulate data and advance time. It is independent of Settings → Watch tests. The firmware does not include Bluetooth yet. The temporary web portal configures the network, location and customization. The time, battery and diagnostic data of the simulator are not from Watchy.
