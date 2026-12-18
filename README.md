# AltirOS 0.9.8-beta.3

AltirOS es un sistema en español para el reloj Watchy. Puedes cambiar la esfera, consultar el tiempo, contar pasos, programar alarmas y cuidar una mascota virtual con cuatro botones. La pantalla de tinta electrónica conserva la imagen mientras el reloj duerme.

![Nueve esferas de AltirOS, desde Minimal hasta Actividad](Esferas.png)

Esta versión **beta** está dirigida a Watchy v2.0. Para conocer la interfaz puedes empezar con el simulador. Para usar AltirOS en el reloj necesitas instalar el programa desde un computador una sola vez por versión. Después podrás añadir esferas y aplicaciones desde el teléfono.

[Instalación](#instalación-en-el-reloj) · [Manual de usuario](Manual.md) · [Historial de cambios](CHANGELOG.md)

## Pruébalo sin reloj

1. En GitHub, pulsa **Code → Download ZIP** y descomprime el archivo en tu computador.
2. Abre **AltirOS.html** con Chrome o Safari. Funciona sin instalar programas.
3. Verás Cumbre. Para probar las aplicaciones opcionales, actívalas desde Ajustes → Plugins.
4. Pulsa **Enter** para abrir el menú, **↑** o **↓** para moverte y **Esc** para volver. También puedes hacer clic en los botones del reloj.

En **Pruebas** puedes adelantar la hora, cambiar la batería y probar una esfera. Los datos del simulador son de ejemplo. Los cambios se quedan en tu navegador.

## Instalación en el reloj

Esta versión está preparada para **Watchy v2.0 con ESP32-PICO-D4**, 4 MB de memoria, pantalla de 200 × 200 y acelerómetro BMA423. Comprueba el modelo antes de continuar. La instalación reemplaza el programa que tiene el reloj. Conserva una copia si quieres recuperarlo.

Necesitas un cable USB que transmita datos y [Arduino IDE](https://www.arduino.cc/en/software), el programa que envía AltirOS al reloj. Descarga el proyecto completo con **Code → Download ZIP** y descomprímelo. Si ya tienes Arduino IDE configurado con estas versiones, pasa al paso 3.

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

**Hora y clima.** Abre **Ajustes → WiFi → Configurar**. Pulsa Arriba para ver el QR y escanéalo con el teléfono. Acepta permanecer en la red sin Internet. Abre [el panel del reloj](http://192.168.4.1/), guarda tu red y ciudad, cierra el panel con Atrás en el reloj y elige Sincronizar. Si la red ya está guardada, verás su nombre y la ubicación. Deja la contraseña vacía para conservarla.

## Esferas y aplicaciones

Un plugin es un archivo `.altiro` que añade una o varias esferas y aplicaciones. Puedes tener varias esferas activas a la vez. Por ejemplo, si habilitas Estado y Cumbre, ambas aparecerán en **Menú → Esferas**. Usa las flechas para comparar las vistas previas y pulsa **OK** para elegir la que se verá al mirar la hora.

Para recibir una vibración a la hora en punto, abre **Ajustes → Señal horaria**. Está apagada de fábrica. Puedes activarla todo el día o [elegir las horas](Manual.md#señal-horaria-y-memoria).

Los cinco paquetes de fábrica ya vienen incluidos. Para activar uno, mantén **OK** desde la esfera, abre **Plugins**, busca el nombre con las flechas y confirma **Activar**. Elige la esfera que quieras usar en **Menú → Esferas**.

## Cinco plugins de fábrica

Al encender el reloj por primera vez, verás **Cumbre**. Si ya usabas otra esfera externa se respeta esa elección. Las otras cuatro aplicaciones quedan instaladas y desactivadas. Puedes usarlas sin descargar nada al teléfono.

| Archivo para reinstalar | Estado inicial | Qué incluye |
|---|---|---|
| [Cumbre](Plugins/Cumbre.altiro) | Activo | Esfera de montaña con pasos y meta |
| [Mascota](Plugins/Mascota.altiro) | Desactivado | Cuidados y esferas Mascota y Pixel con la misma mascota |
| [Astro](Plugins/Astro.altiro) | Desactivado | Astronomía y esfera Lunar |
| [18 SEP](Plugins/18SEP.altiro) | Desactivado | Cuenta regresiva y esfera con bandera chilena |
| [Tarot](Plugins/Tarot.altiro) | Desactivado | Galería de 22 cartas y esfera Tarot |

## Instalar un plugin desde el teléfono

1. Descarga el archivo `.altiro` en el teléfono mientras tengas Internet. En GitHub abre el archivo y pulsa el botón de descarga.
2. Abre **Ajustes → WiFi → Configurar** en el reloj. Pulsa **Arriba** y escanea el QR. Acepta seguir conectado aunque el teléfono avise que la red carece de Internet.
3. Abre [el gestor de plugins](http://192.168.4.1/plugins) en Chrome o Safari. Si la ventana automática de la red impide seleccionar archivos, ciérrala y usa el navegador.
4. Selecciona el archivo, pulsa **Revisar paquete**, revisa los permisos y confirma. Cuando aparezca «Cambios guardados», vuelve a la pantalla de la clave y pulsa **Atrás** para cerrar la red.
5. Busca las aplicaciones en el menú y las esferas en **Esferas**. Desde **Ajustes → Plugins** puedes activar, desactivar o eliminar cada paquete. Desactivarlo conserva sus archivos. Eliminarlo libera espacio.

[Gestión y solución de problemas](Manual.md#gestionar-plugins-desde-el-reloj)

### Diseña tu esfera sin programar

Descarga el proyecto y abre [AltirOS.html](AltirOS.html) en tu navegador. Pulsa **Abrir Studio**. Puedes arrastrar la hora, colocar una foto de fondo y añadir indicadores. Elige **Probar en reloj virtual** para ver la esfera en el simulador. **Exportar .altiro** guarda el archivo que puedes instalar desde el celular. [Guía paso a paso](Manual.md#altiros-studio).

Pulsa **Nueva analógica** para empezar con agujas o añade la capa **Reloj analógico** a tu diseño. [Órbita](Plugins/Orbita.altiro) combina manecillas, fecha, batería y Luna. Puedes mover cada elemento desde la lista de capas.

![Órbita con tres posiciones de las manecillas y fases de la Luna](Orbita.png)

Prueba [Selene](Plugins/Selene.altiro) en **Abrir Studio → Importar .altiro**. Cambia la fecha de prueba y observa cómo varían la fase lunar, el porcentaje de iluminación y la barra. Para instalar los nuevos elementos en el reloj, usa la versión 0.9.8-beta.1.1 o una posterior.

![Selene con la Luna creciente, llena y menguante](Selene.png)

### Crea tu propio plugin

Para probar un ejemplo, instala [Brisa](SDK/brisa.altiro) desde el teléfono y elige **brisa** en Esferas. En el menú encontrarás **ritmo**, con tu meta de pasos y el porcentaje del día transcurrido. Si quieres cambiar el diseño, la [guía del SDK](SDK/README.md) explica cómo editar una plantilla y convertirla en un archivo instalable.

### Actualización desde una versión anterior

Si ya usas la beta 2, instala la beta 3 sin borrar la memoria. Puedes conservar tus archivos .altiro. En el teléfono, vuelve a abrir **Plugins** para ver el panel actualizado. Al pulsar **Revisar paquete** te avisará si ya tienes esa versión.

Desde la beta 2, al arrancar el reloj actualiza los paquetes de fábrica que siguen instalados si hay espacio para una copia temporal. Comprueba la versión 2.0.0 en **Ajustes → Plugins**. Mascota, Astro, 18 SEP y Tarot conservan sus funciones. Cumbre puede abrirse como una esfera editable en Studio. Las extensiones que hayas eliminado siguen fuera del catálogo.

Conserva Huge APP y el borrado completo desactivado al cargar el firmware. Los nuevos archivos de los cinco paquetes requieren beta 2. Para más información consulta el [manual](Manual.md).

### Descargas opcionales

| Paquete | Qué añade |
|---|---|
| [Dúo](Plugins/Duo.altiro) | Dos esferas y dos aplicaciones en un solo archivo. Requiere la alfa 2 o posterior |
| [Horizonte](Plugins/Horizonte.altiro) | Esfera y aplicación de pasos e iluminación lunar |
| [Estado](Plugins/Estado.altiro) | Esfera con indicadores de alarmas, cronómetro, temporizador y señal horaria |
| [Pulso](Plugins/Pulso.altiro) | Aplicación de batería y Luna con vibración al pulsar OK |
| [Medianoche](Plugins/Medianoche.altiro) | Esfera con los minutos restantes del día |
| [Contador](Plugins/Contador.altiro) y [Panel](Plugins/Panel.altiro) | Contador manual y panel de actividad, hora y batería |
| [Principal](Plugins/Principal.altiro) y [Clásica](Plugins/Clasica.altiro) | Esferas digitales de siete segmentos |

![Esfera y dos páginas de Horizonte en el simulador](Horizonte.png)

## Si el reloj se reinicia

Si aparece **Índice dañado**, evita borrar la memoria. El reloj bloquea los cambios para proteger los plugins. Consulta la [guía de recuperación](Manual.md#recuperación).

Mantén **Atrás y OK** pulsados al arrancar el reloj. Son los dos botones de la izquierda. En modo seguro verás la hora y podrás revisar los plugins sin ejecutarlos. Para volver al modo normal entra en **Ajustes → Sistema**, pulsa dos veces Arriba y abre **Recuperación**.

**Restablecer de fábrica** borra los datos personales y los plugins añadidos, y recupera los cinco paquetes originales en la instalación estándar. Para resolver un problema con una esfera, prueba primero a desactivarla desde Ajustes → Plugins.

[Ver opciones de recuperación](Manual.md#recuperación)

## Más información

- [Manual de usuario](Manual.md) · Botones, funciones y solución de problemas.
- [Documentación técnica](Documentacion-tecnica.md) · Arquitectura, compilación, almacenamiento y pruebas.
- [Formato de las esferas](Plugins/Formato.md) · Cómo crear un archivo `.altiro`.
- [Historial de cambios](CHANGELOG.md) y [hoja de ruta](AltirOS-Hoja-de-ruta-y-plugins.md).

## Licencia

El código original de AltirOS se publica bajo la [licencia MIT](LICENSE). Los componentes de terceros conservan sus propios avisos y condiciones. Consulta la [licencia de SQFMI](AltirOS/LICENSE), la [licencia de Berry](AltirOS/src/berry/LICENSE), los [controladores Bosch](AltirOS/src/bosch/) y la atribución de [pantalla](AltirOS/src/Display.h). Las imágenes de esta guía se generaron con datos de prueba.
