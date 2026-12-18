# Berry apps · 0.9.10-alpha.3

**English** | [Español](API10.es.md)

Copy [vasos.json](vasos.json) and [vasos.be](vasos.be) together. Change both IDs for a new project. Set berry to the local .be filename and permisos to the required data groups. From the project root, with Python 3.9+ and a C++17 compiler, run

```sh
python3 SDK/altiro.py compilar SDK/vasos.json
python3 SDK/altiro.py inspeccionar SDK/vasos.altiro
```

Install [vasos.altiro](vasos.altiro) from Plugins in your phone browser. Enable vasos-berry and open vasos. Change the count with the arrows and save with OK. Increase the package version before reinstalling. The SDK validates the package structure and grammar. Runtime values and drawing bounds are checked during execution.

## Linked faces and preferences

In the script component set `meta` to 1–63 and `reinicio_diario` to true or false. A goal of 0 disables this setting. Use `state_goal()`, `state_daily()` and `state_progress()` for the target, reset flag (0 or 1) and percentage capped at 100. Call state_set before reading progress after an edit.

Add a face component with layers `valor_app`, `meta_app`, `avance_app`, `barra_app`, `imagen_meta` or `texto_app`. For dynamic text set `valor` to `{count}/{goal}`. The aliases `{valor}`, `{vasos}`, `{meta}` and `{meta_diaria}` are accepted. Text reserves 2 cells per variable. See [the example](vasos.json).

## Execution

The watch starts a fresh VM on entry and on button presses. Redraw the entire scene each time. Back exits. Holding OK opens system options. Open AltirOS.html and choose **Create app → Vasos** to try the example offline.

- Use one statement per line, up to 32 nonempty lines, 768 ASCII bytes and 8 drawing calls including both branches. Use spaces. Strings use single quotes without escapes.
- Declare variables a through h outside conditions. Assign a literal integer from 0 to 9999, a variable or a getter. You can add or subtract one integer literal. Use a single level of if with end and ==, !=, <, >, <= or >=. Compare the language with ==. No loops, imports, custom functions or direct hardware access.
- event_kind() returns 1 on entry and 4 on a button. event_key() returns 0 on entry, 1 for Up, 2 for Down and 3 for OK. system_language() returns 'en' or 'es'.
- state_get() reads the working value. state_set(a) stages an integer from 0 to 63. OK commits it after a successful frame. Back discards unsaved edits. One scripted app per V3 package, optionally with faces. Its value shares the package counter in the web panel. Removing the package removes the value.
- The VM has a 32 KiB allocation budget and an instruction watchdog. A failed run discards the pending frame. These checks do not establish that arbitrary code is safe. Use trusted projects.

## Data permissions

| permisos | Getters |
|---|---|
| reloj | clock_hour(), clock_minute(), clock_day(), clock_month(), astro_moon() in percent |
| bateria | battery_percent() |
| actividad | activity_steps() or -1 if unavailable, activity_goal() |
| clima | weather_temperature() in cached Celsius or nil |

## Drawing

Coordinates start at the top left on a 200 × 200 screen. display_text(x,y,scale,'text') requires literal coordinates and scale 1–6. Use str(a) instead of the quoted text for a value. Allow 6 × 8 pixels per character times scale, at most 33 characters. display_font(0) uses regular text and display_font(1) uses bold.

Other calls accept integer literals, variables or getters. Keep each shape inside the screen.

- display_pixel(x,y), display_icon(x,y), display_line(x,y,x2,y2)
- display_rect(x,y,w,h), display_fill_rect(x,y,w,h), display_progress(x,y,w,h,percent)
- display_circle(x,y,r), display_disc(x,y,r)
