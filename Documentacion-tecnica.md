# AltirOS 0.9.3 · Documentación técnica

## Plataforma y compilación

Watchy v2.0 con ESP32-PICO-D4, 4 MB de flash, acelerómetro BMA423 y pantalla monocroma de 200 × 200. La compilación de referencia usa el paquete de Espressif 4.0.0, partición Huge APP de 3 MiB sin OTA y velocidad de carga de 115200. El [manual](Manual.md) explica los controles y [LEEME](AltirOS/LEEME.md) la instalación.

Con las dependencias GxEPD2, Adafruit GFX, Time, DS3232RTC y Rtc_Pcf8563 instaladas, ejecuta desde la carpeta que contiene AltirOS.html

```sh
arduino-cli compile --fqbn esp32:esp32:watchy:Revision=v20,PartitionScheme=huge_app,UploadSpeed=115200 AltirOS
```

La compilación final ocupa 1.509.358 de 3.145.728 bytes de aplicación y 58.056 de 327.680 bytes de RAM estática. La RAM indicada no incluye las reservas dinámicas de TLS, WiFi o JSON. Rtc_Pcf8563 declara arquitectura AVR y genera una advertencia en ESP32.

## Auditoría 0.9.3

| Medida | 0.9.2 | 0.9.3 |
|---|---:|---:|
| Programa según Arduino CLI | 1.493.678 B | 1.509.358 B |
| RAM global estática | 58.056 B | 58.056 B |
| Margen de aplicación según compilador | 1.652.050 B | 1.636.370 B |

El archivo de aplicación .bin ocupa 1.510.496 B con su empaquetado. El reloj usa ESP.getSketchSize() y redondea los KiB. Se mantiene la tabla de particiones. Huge APP asigna 3.072 KiB de aplicación, 896 KiB SPIFFS, 20 KiB NVS, 8 KiB de datos OTA y 64 KiB de volcado. El resto corresponde a los 36 KiB iniciales reservados.

El incremento neto es de 15.680 bytes. Quedan pendientes los picos de RAM, tiempos de acceso a SPIFFS, autonomía y precisión de las marcas tras el sueño profundo en hardware.

## Selector de la 0.9.3

Los índices 14 a 21 representan las ocho entradas externas. La navegación omite los huecos y el ID retirado 5. Solo se lee el paquete previsualizado. El evento Preview utiliza el mismo lienzo de 200 × 200 que las integradas. Al confirmar se valida la lectura y se guarda el índice activo en el catálogo de la 0.9.2. Minimal permanece disponible sin SPIFFS.

LCD093.h dibuja HH:MM mediante segmentos biselados con una máscara por cifra. Las variantes externas Principal y Clásica usan la operación 11. No requieren fuentes adicionales ni refrescos por segundo.

## Preferencias web

GET /perfil devuelve ciudad, SSID, UTC y coordenadas resueltas sin exponer la contraseña. Una contraseña vacía conserva la clave con el mismo SSID. GET /datos devuelve los 31 campos de diseño. El portal recarga ambos formularios en pageshow. La personalización se aplica al salir con Atrás. Se probaron los scripts con un formulario y respuestas simulados.

## Gestor de esferas

Portal092.h sirve GET /plugins y GET /catalogo. POST /plugins recibe archivos binarios de hasta 8192 bytes o una orden de dos bytes (A activar, D desactivar, I invertir, X retirar y un índice ASCII de 0 a 7). El origen admitido es http://192.168.4.1. El portal funciona en la red temporal del reloj.

Manager092.h y Storage09.cpp mantienen ocho entradas en plugins92 de NVS. Cada una contiene identificador, versión, tamaño, tono y banco. Una actualización requiere una versión superior. Se escribe el banco alternativo, se relee y valida antes de cambiar el catálogo. La versión anterior se retira después. Una interrupción puede dejar un archivo huérfano que bloquee la siguiente escritura. No se sobrescriben destinos ocupados. La recuperación ante cortes reales queda para la fase 0.9.5.

Plugin091.h comprueba la estructura y el CRC. PluginView091.h dibuja los datos. La esfera integrada Cumbre se lee desde el programa. La externa se lee en cada dibujo de inicio, con una reserva temporal del tamaño del archivo y sin nuevos despertares. Si falla, se muestra la esfera integrada. El identificador interno 5 queda reservado. La migración lo convierte en Minimal y conserva la numeración de las otras 13 esferas.

El cronómetro calcula centésimas con división entera del tiempo transcurrido en milisegundos. Para reducir el efecto de la duración de la pulsación se usa la muestra previa a la espera de liberación del botón. No hay refrescos cada 10 ms.

Las pruebas locales del gestor utilizaron archivos temporales y sustitutos de SPIFFS y NVS. Se ejercitaron instalación, cambio de tono, activación, recarga, actualización, rechazo de archivos alterados, espacio insuficiente, fallo de guardado, desactivación y borrado. La comunicación desde el teléfono y el consumo real requieren pruebas físicas.

Audit081.h usa el monitor local del heap de ESP-IDF para memoria interna de 8 bits. Conserva en memoria RTC el menor valor por operación desde el arranque. El portal incluye inicio, manejo de peticiones, QR y cierre. HTTPS comprende la petición y su limpieza, sin el análisis JSON posterior. El dibujo incluye paint fuera del portal. Los mínimos no se suman. El registro audit081 ocupa 40 B de memoria RTC.

La vista previa con franja reutiliza el lienzo de 200 × 200 a un bit. El recorrido ascendente evita sobrescribir filas aún pendientes de lectura. Se elimina una reserva temporal de 5.000 B. En la 0.9.1 se compararon 520 salidas de vista previa del banco de pruebas local con la 0.9.0, píxel a píxel, sin diferencias. Son 13 esferas, 20 combinaciones de personalización y 2 temas.

En el portal se limita la lectura del RTC a una por segundo. Una alarma pendiente permite seguir usando el QR y se presenta al cerrar la red. El temporizador se revisa cada 250 ms durante el portal. La prueba de descarga toma las muestras que ya se realizan al despertar y guarda el resultado final en run081. No introduce despertares periódicos ni escrituras adicionales por muestra.

La referencia física de autonomía y los mínimos de RAM están pendientes de medición. Sigue el protocolo del [manual](Manual.md). La captura usa valores de prueba. No se ha instalado la versión en el dispositivo.

## Arquitectura y almacenamiento 0.9.2

Modules09.h mantiene 17 identificadores estables para los módulos integrados, incluidos los que se abren desde Ajustes. Builtin09.h conecta apertura, entrada y dibujo. El núcleo conserva suspensión, avisos, atajos y escritura de preferencias. Las subpantallas compartidas mantienen su navegación interna. El registro es estático y los recursos permanecen en el firmware.

Storage09.cpp monta SPIFFS al consultar Archivos, gestionar paquetes o dibujar una esfera externa y lo desmonta al terminar. Solo admite la partición spiffs sin cifrar en 0x310000 de 0xE0000 bytes. Si falla el montaje, comprueba la región completa en bloques de 1024 bytes antes de permitir la preparación manual. Un solo byte distinto de 0xFF o un error de lectura impiden formatear. No se programa trabajo periódico adicional.

Con OK se escribe altir09.tmp, se cierra y relee, se renombra a altir09.id y se verifica tras volver a montar. Una marca temporal completa puede recuperarse con OK. Un registro parcial o incompatible queda protegido. Esta prueba comprueba una marca pequeña y no garantiza la recuperación ante cualquier corte. El margen estimado es max(0, total × 3/4 − usado). Los 896 KiB asignados incluyen el coste interno de SPIFFS.

El banco local simuló el controlador de particiones y usó archivos temporales para probar lectura, espacio insuficiente, fallo de montaje, disposición incorrecta, marca pendiente y conflicto. El reloj informó de 1 KiB ocupado de 816 KiB tras inicializar en la 0.9.1. Se mantiene Huge APP. La medición no incluye una prueba de apagado durante una escritura.

## Módulos y flujo de ejecución

| Archivo en AltirOS | Responsabilidad |
|---|---|
| AltirOS.ino | Lee el motivo de activación, procesa avisos y pulsaciones, coordina red, dibujo y suspensión |
| src/State.h, Pets.h, Daily.h | Estado, mascotas, historial y orden del menú |
| src/Navigation.h, Interface.h, Icons.h | Selección, retorno, accesos directos e iconos. La bandera usa un dibujo de 36 × 24 píxeles |
| src/TimeTools.h, TimeActions.h, TimerAlert.h, TimeViews.h | Temporización, alarmas, interrupción de los pulsos y presentación |
| src/Online.cpp, Online.h, OnlineViews.h, PortalQR.h | Portal HTTP local, QR, perfil, NTP, geocodificación y clima |
| src/Astronomy.h, SkyView.h | Fases y cruce del horizonte sin red |
| src/Steps.cpp, DailyViews.h | Sensor, actividad y estimaciones de batería |
| src/Views.h, ExtraFaces.h | Selección del dibujo y esferas |

La esfera se actualiza por minuto o pulsación. Las demás pantallas vuelven al inicio tras 120 segundos de inactividad excepto WiFi y su portal. Al vencer el temporizador, due04 marca el final antes de emitir los pulsos. Si Timer sigue abierto se repinta una vez tras la secuencia. Una pulsación durante la alerta se consume al silenciarla. El siguiente OK vuelve a iniciar la duración guardada.

## Compatibilidad de datos

El espacio de preferencias altir02 mantiene state, prefs03, daily05, schedule04 y profile06. Para actualizar conserva el esquema de particiones y desactiva el borrado de flash. La tabla menu08 conserva los identificadores anteriores y cambia su orden visual a 0, 9, 10, 11, 12, 4, 13, 14, 1, 5, 6, 16, 2. Los índices 3, 7, 8 y 15 siguen siendo accesibles desde Ajustes y por atajo. La máscara de visibilidad conserva sus posiciones.

Forecast06 incorpora tres registros Day08 y una marca de disponibilidad. La caché weather92 incorpora la máxima y mínima del índice diario 0. Los índices 1 a 3 conservan el pronóstico. Sincroniza de nuevo después de actualizar o volver a una versión anterior. La actualización reinicia contadores en curso. Las preferencias de red siguen almacenadas en el dispositivo. Evita compartir volcados de flash.

## Tarot y personalización

Arcana.h contiene 22 ilustraciones de 152 × 152 a un bit (63.536 bytes en total), títulos y lecturas. Tarot.h dibuja la galería. La tarjeta diaria usa el número de día civil multiplicado por siete más tres, módulo 22. Cada carta aparece una vez por ciclo. La esfera ocupa el índice 12 y la aplicación el 16. La visibilidad de Tarot reutiliza el bit 15 de WiFi, ahora dentro de Ajustes. Si habías ocultado WiFi anteriormente, habilita Tarot en Menú visible.

Style.h define un registro de 31 bytes. Incluye orden de menú, opciones por esfera, esfera, carta y atajos. Studio.h sirve el editor local sin dependencias externas. El portal expone GET /estilo, GET /datos y POST /guardar. La configuración se codifica con letras y se valida antes de aplicarla al cerrar el portal. La clave look08 conserva la personalización en altir02. La esfera y los atajos se recuperan de state y prefs03. Para volver a una versión previa selecciona primero una esfera y atajos que existan en ella.

La franja opcional usa un lienzo monocromo temporal de 5.000 bytes. Si falla la reserva se muestra la esfera sin franja. Se ensayaron las 22 selecciones, los 20 estilos por esfera, la navegación, el cambio de orden y el restablecimiento en pruebas locales. Falta verificar el portal desde el teléfono y la pantalla física.

## Pronóstico

La consulta HTTPS a [Open-Meteo](https://open-meteo.com/en/docs) utiliza timezone=auto y forecast_days=4. Los campos diarios son temperature_2m_min, temperature_2m_max, weather_code y precipitation_probability_max. El índice 0 corresponde a hoy. Se guardan los índices 1 a 3. Se comprueban números finitos, rangos y el orden de temperaturas. Un pronóstico incompleto deja disponibles las condiciones actuales. Las fechas se calculan desde la fecha local de descarga y se señala si ha pasado el día. No hay descargas periódicas en segundo plano.

## Verificación

Se compiló para Watchy y se probaron navegación, visibilidad, retorno de submenús, repetición del temporizador, interrupción de pulsos, cambio de fecha y análisis de JSON con datos de prueba. [Pantallas](Pantallas.png) muestra el renderizado del firmware con valores simulados. AltirOS.html es una implementación independiente con clima de ejemplo.

En el dispositivo quedan por comprobar los datos reales de la siguiente sincronización, la conservación efectiva de preferencias y mascotas, la respuesta física de botones y vibración, la autonomía y la legibilidad de la tinta electrónica.
