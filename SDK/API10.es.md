# Aplicaciones Berry · 0.9.10-alpha.3

[English](API10.md) | **Español**

Copia juntos [vasos.json](vasos.json) y [vasos.be](vasos.be). Cambia ambos identificadores para un proyecto nuevo. En berry indica el nombre local del archivo .be y en permisos los grupos de datos necesarios. Desde la raíz del proyecto, con Python 3.9+ y un compilador C++17, ejecuta

```sh
python3 SDK/altiro.py compilar SDK/vasos.json
python3 SDK/altiro.py inspeccionar SDK/vasos.altiro
```

Instala [vasos.altiro](vasos.altiro) desde Plugins en el navegador del teléfono. Activa vasos-berry y abre vasos. Cambia el contador con las flechas y guarda con OK. Aumenta la versión del paquete antes de reinstalarlo. El SDK valida la estructura y la gramática. Los valores y los límites de dibujo se comprueban durante la ejecución.

## Esferas vinculadas y preferencias

En el componente de script define `meta` de 1 a 63 y `reinicio_diario` como true o false. Una meta de 0 desactiva este ajuste. Usa `state_goal()`, `state_daily()` y `state_progress()` para obtener la meta, el reinicio (0 o 1) y el porcentaje limitado a 100. Llama a state_set antes de leer el avance tras un cambio.

Agrega una esfera con capas `valor_app`, `meta_app`, `avance_app`, `barra_app`, `imagen_meta` o `texto_app`. Para texto dinámico usa `valor` con `{count}/{goal}`. Se aceptan los alias `{valor}`, `{vasos}`, `{meta}` y `{meta_diaria}`. Cada variable reserva 2 caracteres. Consulta [el ejemplo](vasos.json).

## Ejecución

El reloj inicia una máquina virtual nueva al entrar y al pulsar botones. Dibuja toda la escena en cada ejecución. Atrás sale. Mantener OK abre las opciones del sistema. Abre AltirOS.html y elige **Crear aplicación → Vasos** para probar el ejemplo sin conexión.

- Usa una instrucción por línea, hasta 32 líneas no vacías, 768 bytes ASCII y 8 llamadas de dibujo contando ambas ramas. Usa espacios. Los textos llevan comillas simples sin escapes.
- Declara variables de la a a la h fuera de las condiciones. Asigna un entero literal de 0 a 9999, una variable o una función de lectura. Puedes sumar o restar un entero literal. Usa un solo nivel de if con end y ==, !=, <, >, <= o >=. Compara el idioma con ==. No se admiten bucles, importaciones, funciones propias ni acceso directo al hardware.
- event_kind() devuelve 1 al entrar y 4 al pulsar. event_key() devuelve 0 al entrar, 1 para Arriba, 2 para Abajo y 3 para OK. system_language() devuelve 'en' o 'es'.
- state_get() lee el valor de trabajo. state_set(a) prepara un entero de 0 a 63. OK lo guarda tras un dibujo correcto. Atrás descarta las ediciones sin guardar. Se admite una aplicación con script por paquete V3, con esferas opcionales. El valor se comparte con el contador del paquete en el panel web. Eliminar el paquete elimina el valor.
- La máquina virtual tiene un límite de asignación de 32 KiB y un contador de instrucciones que interrumpe la ejecución. Un fallo descarta el dibujo pendiente. Estos controles no garantizan la seguridad de código arbitrario. Usa proyectos de confianza.

## Permisos de datos

| permisos | Funciones de lectura |
|---|---|
| reloj | clock_hour(), clock_minute(), clock_day(), clock_month(), astro_moon() en porcentaje |
| bateria | battery_percent() |
| actividad | activity_steps() o -1 sin datos, activity_goal() |
| clima | weather_temperature() en grados Celsius guardados o nil |

## Dibujo

Las coordenadas parten de la esquina superior izquierda de una pantalla de 200 × 200. display_text(x,y,escala,'texto') exige coordenadas literales y escala 1–6. Usa str(a) en lugar del texto entre comillas para un valor. Reserva 6 × 8 píxeles por carácter multiplicados por la escala, hasta 33 caracteres. display_font(0) usa texto normal y display_font(1) negrita.

Las demás llamadas aceptan enteros literales, variables o funciones de lectura. Mantén cada figura dentro de la pantalla.

- display_pixel(x,y), display_icon(x,y), display_line(x,y,x2,y2)
- display_rect(x,y,w,h), display_fill_rect(x,y,w,h), display_progress(x,y,w,h,percent)
- display_circle(x,y,r), display_disc(x,y,r)
