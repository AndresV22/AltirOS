# AltirOS 0.9.6

AltirOS es un sistema en español para el reloj Watchy. Puedes cambiar la esfera, consultar el tiempo, contar pasos, programar alarmas y cuidar una mascota virtual con cuatro botones. La pantalla de tinta electrónica conserva la imagen mientras el reloj duerme.

![Nueve esferas de AltirOS, desde Minimal hasta Actividad](Esferas.png)

## Nueva esfera Medianoche

[Descarga Medianoche.altiro](Plugins/Medianoche.altiro) en el teléfono. Sigue los pasos de instalación de plugins que aparecen más abajo y elige **medianoche** en Esferas. A las 23:59 verás 0001 minuto hasta el día siguiente. A las 00:00 vuelve a 1440. Es la primera esfera que usa el motor Berry incluido en AltirOS. No necesitas instalar bibliotecas adicionales para Berry.

## Si el reloj se reinicia

Si aparece **Índice dañado**, evita borrar la memoria. El reloj bloquea los cambios para proteger los plugins. Consulta la [guía de recuperación](Manual.md#recuperación).

Mantén **Atrás y OK** pulsados al arrancar el reloj. Son los dos botones de la izquierda. En modo seguro verás la hora y podrás revisar los plugins sin ejecutarlos. Para volver al modo normal entra en **Ajustes → Sistema**, pulsa dos veces Arriba y abre **Recuperación**.

**Restablecer de fábrica** borra los datos personales y los plugins añadidos, y recupera los cinco paquetes originales en la instalación estándar. Para resolver un problema con una esfera, prueba primero a desactivarla desde Ajustes → Plugins.

[Ver opciones de recuperación](Manual.md#recuperación)

## Cinco plugins de fábrica

Al encender el reloj por primera vez, verás **Cumbre**. Si ya usabas otra esfera externa se respeta esa elección. Las otras cuatro aplicaciones quedan instaladas y desactivadas. Puedes usarlas sin descargar nada al teléfono.

| Archivo para reinstalar | Estado inicial | Qué incluye |
|---|---|---|
| [Cumbre](Plugins/Cumbre.altiro) | Activo | Esfera de montaña con pasos y meta |
| [Mascota](Plugins/Mascota.altiro) | Desactivado | Cuidados y esferas Mascota y Pixel con la misma mascota |
| [Astro](Plugins/Astro.altiro) | Desactivado | Astronomía y esfera Lunar |
| [18 SEP](Plugins/18SEP.altiro) | Desactivado | Cuenta regresiva y esfera con bandera chilena |
| [Tarot](Plugins/Tarot.altiro) | Desactivado | Galería de 22 cartas y esfera Tarot |

**Prueba Mascota.** Mantén OK para abrir Ajustes. Desde Formato pulsa cuatro veces Arriba, confirma Plugins y busca mascota con las flechas. Pulsa OK y confirma Activar. En el menú encontrarás Mascota y en Esferas podrás elegir Mascota o Pixel.

![Esferas y aplicaciones opcionales dibujadas con datos de prueba](Modulos.png)

**Espacio disponible.** Puedes instalar todos los paquetes que quieras, siempre y cuando haya memoria disponible. En la web del reloj, Personalización y Plugins muestran cuánto espacio queda para instalar. Si quedan menos de 64 KiB aparece un aviso. Desactivar conserva el archivo. Eliminar libera su espacio y puedes reinstalarlo con los enlaces de la tabla.

## Instala aplicaciones desde el teléfono

![Menú con dos aplicaciones, contador, ajustes y las tres páginas del panel](Aplicaciones.png)

1. Guarda [Contador.altiro](Plugins/Contador.altiro) y [Panel.altiro](Plugins/Panel.altiro) en el teléfono. En GitHub usa el botón de descarga del archivo.
2. Con AltirOS 0.9.6 instalado, comprueba que **Ajustes → Sistema → Arriba → Archivos** indique «Verificado». Si indica «Sin inicializar» o «Disponible», pulsa OK.
3. Abre **Ajustes → WiFi → Configurar** y pulsa Arriba para conectarte por QR. Mantén la conexión aunque no tenga Internet.
4. Abre Chrome o Safari fuera de la ventana automática del WiFi. En [Gestionar plugins](http://192.168.4.1/plugins), elige un archivo, pulsa **Revisar paquete** y confirma. Espera «Cambios guardados» antes de instalar el siguiente.
5. Sal de la red con Atrás en el reloj. Abre el menú y pulsa Arriba desde el primer icono para ir al final. Allí aparecen las aplicaciones instaladas. Mantén OK dentro de una aplicación para configurarla.

Para gestionar los archivos sin teléfono, entra en **Ajustes → Plugins**. Busca el paquete con las flechas y pulsa **OK**. Puedes activarlo, desactivarlo o eliminarlo. [Ver los pasos en el manual](Manual.md#gestionar-plugins-desde-el-reloj).

También puedes probarlas en el simulador desde **Pruebas → Plugins de esfera y aplicaciones**. Recargar la página restaura la selección de fábrica de los plugins.

## Esferas de siete segmentos

![Principal y Clásica con números de siete segmentos](Digitales.png)

Guarda [Principal](Plugins/Principal.altiro) o [Clásica](Plugins/Clasica.altiro) en tu teléfono. Tras instalarlas desde el panel del reloj, abre **Menú → Esferas**. Las esferas externas aparecen al final con la marca **EXT**. Usa las flechas para verlas y OK para elegir una. Las originales siguen disponibles.

## Pruébalo sin reloj

1. En GitHub, pulsa **Code → Download ZIP** y descomprime el archivo en tu computador.
2. Abre **AltirOS.html** con Chrome o Safari. Funciona sin instalar programas.
3. Verás Cumbre. Para probar las aplicaciones opcionales, actívalas desde Ajustes → Plugins.
4. Pulsa **Enter** para abrir el menú, **↑** o **↓** para moverte y **Esc** para volver. También puedes hacer clic en los botones del reloj.

En **Pruebas** puedes adelantar la hora, cambiar la batería y probar una esfera. Los datos del simulador son de ejemplo. Los cambios se quedan en tu navegador.

## Antes de instalar en el reloj

Esta versión está preparada para **Watchy v2.0 con ESP32-PICO-D4**, 4 MB de memoria, pantalla de 200 × 200 y acelerómetro BMA423. Comprueba el modelo antes de continuar. La instalación reemplaza el programa que tiene el reloj. Conserva una copia si quieres recuperarlo.

Necesitas un cable USB que transmita datos y [Arduino IDE](https://www.arduino.cc/en/software), el programa que envía AltirOS al reloj. Si ya tienes la 0.9.1, 0.9.2 o 0.9.3, puedes pasar al paso 3.

### 1. Prepara Arduino IDE

Abre **Preferencias** o **Settings**. En **Additional Boards Manager URLs** agrega esta dirección sin borrar las que ya tengas.

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

En **Boards Manager** busca **esp32 by Espressif Systems** e instala la versión **4.0.0**. Así Arduino reconocerá el modelo Watchy.

### 2. Instala las bibliotecas

En **Library Manager** busca e instala por separado **GxEPD2**, **Adafruit GFX Library**, **Time** de Paul Stoffregen, **DS3232RTC** y **Rtc_Pcf8563**. Acepta las dependencias que ofrezca Arduino. AltirOS incluye sus propios controladores de Watchy.

### 3. Conecta y configura el reloj

Abre [AltirOS/AltirOS.ino](AltirOS/AltirOS.ino) desde la carpeta descomprimida. Deja la carpeta `src` junto al archivo. Conecta el reloj y revisa **Tools / Herramientas**.

| Opción | Qué elegir |
|---|---|
| Board | esp32 → Watchy |
| Board Revision | Watchy v2.0 |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| Upload Speed | 115200 |
| Erase All Flash Before Sketch Upload | **Disabled** para conservar los datos |
| Port | El puerto que aparece al conectar el reloj |

Si la luz de carga se enciende y el puerto sigue sin aparecer, prueba otro cable de datos y conecta el reloj directamente al computador.

### 4. Envía AltirOS

Pulsa **✓ Verificar** y espera a que termine. Si solo aparece el aviso de compatibilidad AVR de Rtc_Pcf8563 y la compilación termina correctamente, puedes continuar. Pulsa **→ Subir** y deja el cable conectado hasta que Arduino confirme la carga. El reloj se reiniciará. Comprueba la versión en **Ajustes → Sistema**.

## Primeros pasos

| Botón | Función |
|---|---|
| Superior izquierdo | Atrás |
| Inferior izquierdo | Menú y OK. Mantenlo pulsado desde la esfera para abrir Ajustes |
| Superior derecho | Arriba |
| Inferior derecho | Abajo |

La hora cambia cada minuto. El cronómetro muestra centésimas al consultar, marcar o pausar. Para ahorrar batería, las cifras se mantienen quietas entre pulsaciones.

![Cronómetro con centésimas, temperaturas del día y esfera Cumbre](Novedades.png)

**Hora y clima.** Abre **Ajustes → WiFi → Configurar**. Pulsa Arriba para ver el QR y escanéalo con el teléfono. Acepta permanecer en la red sin Internet. Abre [el panel del reloj](http://192.168.4.1/), guarda tu red y ciudad, cierra el panel con Atrás en el reloj y elige Sincronizar. Si la red ya está guardada, verás su nombre y la ubicación. Deja la contraseña vacía para conservarla. Tras actualizar desde la 0.9.1, vuelve a sincronizar para ver la máxima y la mínima.

**Esferas externas.** Para probar una instalación desde el teléfono, usa [Clásica](Plugins/Clasica.altiro). Cumbre ya viene instalada. Consulta el [manual](Manual.md#gestionar-plugins-desde-el-reloj).

## Más información

- [Manual de usuario](Manual.md) · Botones, funciones y solución de problemas.
- [Documentación técnica](Documentacion-tecnica.md) · Arquitectura, compilación, almacenamiento y pruebas.
- [Formato de las esferas](Plugins/Formato.md) · Cómo crear un archivo `.altiro`.
- [Historial de cambios](CHANGELOG.md) y [hoja de ruta](AltirOS-Hoja-de-ruta-y-plugins.md).

## Licencia

El código original de AltirOS se publica bajo la [licencia MIT](LICENSE). Los componentes de terceros conservan sus propios avisos y condiciones. Consulta la [licencia de SQFMI](AltirOS/LICENSE), los [controladores Bosch](AltirOS/src/bosch/) y la atribución de [pantalla](AltirOS/src/Display.h). Las imágenes de esta guía se generaron con datos de prueba.
