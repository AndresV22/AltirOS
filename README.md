# AltirOS 0.9.3

AltirOS es un sistema en español para el reloj Watchy. Puedes cambiar la esfera, consultar el tiempo, contar pasos, programar alarmas y cuidar una mascota virtual con cuatro botones. La pantalla de tinta electrónica conserva la imagen mientras el reloj duerme.

![Nueve esferas de AltirOS, desde Minimal hasta Actividad](Esferas.png)

## Esferas de siete segmentos

![Principal y Clásica con números de siete segmentos](Digitales.png)

Guarda [Principal](Plugins/Principal.altiro) o [Clásica](Plugins/Clasica.altiro) en tu teléfono. Tras instalarlas desde el panel del reloj, abre **Menú → Esferas**. Las esferas externas aparecen al final con la marca **EXT**. Usa las flechas para verlas y OK para elegir una. Las originales siguen disponibles.

## Pruébalo sin reloj

1. En GitHub, pulsa **Code → Download ZIP** y descomprime el archivo en tu computador.
2. Abre **AltirOS.html** con Chrome o Safari. Funciona sin instalar programas.
3. Si aparece el nombre de la mascota, elige una letra con las flechas y confirma con Enter. Elige FIN para terminar.
4. Pulsa **Enter** para abrir el menú, **↑** o **↓** para moverte y **Esc** para volver. También puedes hacer clic en los botones del reloj.

En **Pruebas** puedes adelantar la hora, cambiar la batería y probar una esfera. Los datos del simulador son de ejemplo. Los cambios se quedan en tu navegador.

## Antes de instalar en el reloj

Esta versión está preparada para **Watchy v2.0 con ESP32-PICO-D4**, 4 MB de memoria, pantalla de 200 × 200 y acelerómetro BMA423. Comprueba el modelo antes de continuar. La instalación reemplaza el programa que tiene el reloj. Conserva una copia si quieres recuperarlo.

Necesitas un cable USB que transmita datos y [Arduino IDE](https://www.arduino.cc/en/software), el programa que envía AltirOS al reloj. Si ya tienes la 0.9.1 o la 0.9.2, puedes pasar al paso 3.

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

**Esferas externas.** Guarda [Cumbre.altiro](Plugins/Cumbre.altiro) en el teléfono antes de conectarte al reloj. Comprueba **Ajustes → Sistema → Arriba → Archivos**. Cuando aparezca «Verificado», abre la red del reloj y elige **Gestionar plugins de esfera** en el panel. Selecciona el archivo, revisa los datos, confirma y pulsa **Activar**. Prueba **Invertir tono** para distinguirlo de la versión integrada. Sal con Atrás y vuelve a la hora.

## Más información

- [Manual de usuario](Manual.md) · Botones, funciones y solución de problemas.
- [Documentación técnica](Documentacion-tecnica.md) · Arquitectura, compilación, almacenamiento y pruebas.
- [Formato de las esferas](Plugins/Formato.md) · Cómo crear un archivo `.altiro`.
- [Historial de cambios](CHANGELOG.md) y [hoja de ruta](AltirOS-Hoja-de-ruta-y-plugins.md).

## Licencia

El código original de AltirOS se publica bajo la [licencia MIT](LICENSE). Los componentes de terceros conservan sus propios avisos y condiciones. Consulta la [licencia de SQFMI](AltirOS/LICENSE), los [controladores Bosch](AltirOS/src/bosch/) y la atribución de [pantalla](AltirOS/src/Display.h). Las imágenes de esta guía se generaron con datos de prueba.
