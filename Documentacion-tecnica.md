# AltirOS 0.9.1 · Documentación técnica

## Plataforma y compilación

Watchy v2.0 con ESP32-PICO-D4, 4 MB de flash, acelerómetro BMA423 y pantalla monocroma de 200 × 200. La compilación de referencia usa el paquete de Espressif 4.0.0, partición Huge APP de 3 MiB sin OTA y velocidad de carga de 115200. El [manual](Manual.md) explica los controles y [LEEME](AltirOS/LEEME.md) la instalación.

Con las dependencias GxEPD2, Adafruit GFX, Time, DS3232RTC y Rtc_Pcf8563 instaladas, ejecuta desde la carpeta que contiene AltirOS.html

```sh
arduino-cli compile --fqbn esp32:esp32:watchy:Revision=v20,PartitionScheme=huge_app,UploadSpeed=115200 AltirOS
```

La compilación final ocupa 1.489.742 de 3.145.728 bytes de aplicación y 58.056 de 327.680 bytes de RAM estática. La RAM indicada no incluye las reservas dinámicas de TLS, WiFi o JSON. Rtc_Pcf8563 declara arquitectura AVR y genera una advertencia en ESP32.

## Auditoría 0.9.1

| Medida | 0.9.0 | 0.9.1 |
|---|---:|---:|
| Programa según Arduino CLI | 1.484.562 B | 1.489.742 B |
| RAM global estática | 58.056 B | 58.056 B |
| Margen de aplicación según compilador | 1.661.166 B | 1.655.986 B |

El archivo de aplicación .bin ocupa 1.490.688 B con su empaquetado. El reloj usa ESP.getSketchSize() y redondea los KiB. Se mantiene la tabla de particiones. Huge APP asigna 3.072 KiB de aplicación, 896 KiB SPIFFS, 20 KiB NVS, 8 KiB de datos OTA y 64 KiB de volcado. El resto corresponde a los 36 KiB iniciales reservados.

El incremento total frente a la 0.9.0 es de 5.180 bytes, incluidos los 1.941 bytes de Cumbre. La RAM global indicada por el compilador permanece igual. Falta medir el consumo dinámico y la autonomía en el reloj.

## Motor de esferas declarativas

Plugin091.h valida el manifiesto, los permisos, las instrucciones y los recursos antes de dibujar. PluginView091.h interpreta el paquete directamente desde la flash del programa. Cumbre091.h contiene los mismos bytes que [Cumbre.altiro](Plugins/Cumbre.altiro). Se evitan montajes de SPIFFS, conexiones y despertares adicionales. El plugin conserva la política de refresco del núcleo. Consulta el [formato](Plugins/Formato.md).

La esfera 13 se guarda con el indicador cumbre091 en NVS y la esfera de respaldo 0 en state. Se mantiene el tamaño de las preferencias y de las mascotas. El firmware acepta 14 esferas y conserva 13 estilos personalizables.

Se probaron los 1.941 recortes posibles y la alteración de un bit en cada byte. También se recalculó el CRC de casos inválidos para comprobar permisos, versiones, coordenadas y recursos. La comparación de 520 imágenes de inicio con la versión anterior resultó idéntica. En el selector cambia el contador de 13 a 14.

Audit081.h usa el monitor local del heap de ESP-IDF para memoria interna de 8 bits. Conserva en memoria RTC el menor valor por operación desde el arranque. El portal incluye inicio, manejo de peticiones, QR y cierre. HTTPS comprende la petición y su limpieza, sin el análisis JSON posterior. El dibujo incluye paint fuera del portal. Los mínimos no se suman. El registro audit081 ocupa 40 B de memoria RTC.

La vista previa con franja reutiliza el lienzo de 200 × 200 a un bit. El recorrido ascendente evita sobrescribir filas aún pendientes de lectura. Se elimina una reserva temporal de 5.000 B. Se compararon 520 salidas de vista previa del banco de pruebas local con la 0.9.0, píxel a píxel, sin diferencias. Son 13 esferas, 20 combinaciones de personalización y 2 temas.

En el portal se limita la lectura del RTC a una por segundo. Una alarma pendiente permite seguir usando el QR y se presenta al cerrar la red. El temporizador se revisa cada 250 ms durante el portal. La prueba de descarga toma las muestras que ya se realizan al despertar y guarda el resultado final en run081. No introduce despertares periódicos ni escrituras adicionales por muestra.

La referencia física de autonomía y los mínimos de RAM están pendientes de medición. Sigue el protocolo del [manual](Manual.md). La captura usa valores de prueba. No se ha instalado la versión en el dispositivo.

## Arquitectura y almacenamiento 0.9.1

Modules09.h mantiene 17 identificadores estables para los módulos integrados, incluidos los que se abren desde Ajustes. Builtin09.h conecta apertura, entrada y dibujo. El núcleo conserva suspensión, avisos, atajos y escritura de preferencias. Las subpantallas compartidas mantienen su navegación interna. El registro es estático y los recursos permanecen en el firmware.

Storage09.cpp monta SPIFFS únicamente al consultar Archivos y lo desmonta al terminar. Solo admite la partición spiffs sin cifrar en 0x310000 de 0xE0000 bytes. Si falla el montaje, comprueba la región completa en bloques de 1024 bytes antes de permitir la preparación manual. Un solo byte distinto de 0xFF o un error de lectura impiden formatear. No se programa trabajo periódico adicional.

Con OK se escribe altir09.tmp, se cierra y relee, se renombra a altir09.id y se verifica tras volver a montar. Una marca temporal completa puede recuperarse con OK. Un registro parcial o incompatible queda protegido. Esta prueba comprueba una marca pequeña y no garantiza la recuperación ante cualquier corte. El margen estimado es max(0, total × 3/4 − usado). Los 896 KiB asignados incluyen el coste interno de SPIFFS.

El banco local simuló el controlador de particiones y usó archivos temporales para probar lectura, espacio insuficiente, fallo de montaje, disposición incorrecta, marca pendiente y conflicto. El reloj informó de 1 KiB ocupado de 816 KiB tras inicializar en la 0.9.0. Se mantiene Huge APP. La medición no incluye una prueba de apagado durante una escritura.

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

Forecast06 incorpora tres registros Day08 y una marca de disponibilidad. La comprobación de tamaño descarta la caché weather06 antigua. Sincroniza de nuevo después de actualizar o volver a 0.7.2. La actualización reinicia contadores en curso. Las preferencias de red siguen almacenadas en el dispositivo. Evita compartir volcados de flash.

## Tarot y personalización

Arcana.h contiene 22 ilustraciones de 152 × 152 a un bit (63.536 bytes en total), títulos y lecturas. Tarot.h dibuja la galería. La tarjeta diaria usa el número de día civil multiplicado por siete más tres, módulo 22. Cada carta aparece una vez por ciclo. La esfera ocupa el índice 12 y la aplicación el 16. La visibilidad de Tarot reutiliza el bit 15 de WiFi, ahora dentro de Ajustes. Si habías ocultado WiFi anteriormente, habilita Tarot en Menú visible.

Style.h define un registro de 31 bytes. Incluye orden de menú, opciones por esfera, esfera, carta y atajos. Studio.h sirve el editor local sin dependencias externas. El portal expone GET /estilo, GET /datos y POST /guardar. La configuración se codifica con letras y se valida antes de aplicarla al cerrar el portal. La clave look08 conserva la personalización en altir02. La esfera y los atajos se recuperan de state y prefs03. Para volver a una versión previa selecciona primero una esfera y atajos que existan en ella.

La franja opcional usa un lienzo monocromo temporal de 5.000 bytes. Si falla la reserva se muestra la esfera sin franja. Se ensayaron las 22 selecciones, los 20 estilos por esfera, la navegación, el cambio de orden y el restablecimiento en pruebas locales. Falta verificar el portal desde el teléfono y la pantalla física.

## Pronóstico

La consulta HTTPS a [Open-Meteo](https://open-meteo.com/en/docs) utiliza timezone=auto y forecast_days=4. Los campos diarios son temperature_2m_min, temperature_2m_max, weather_code y precipitation_probability_max. El índice 0 corresponde a hoy. Se guardan los índices 1 a 3. Se comprueban números finitos, rangos y el orden de temperaturas. Un pronóstico incompleto deja disponibles las condiciones actuales. Las fechas se calculan desde la fecha local de descarga y se señala si ha pasado el día. No hay descargas periódicas en segundo plano.

## Verificación

Se compiló para Watchy y se probaron navegación, visibilidad, retorno de submenús, repetición del temporizador, interrupción de pulsos, cambio de fecha y análisis de JSON con datos de prueba. [Pantallas](Pantallas.png) muestra el renderizado del firmware con valores simulados. AltirOS.html es una implementación independiente con clima de ejemplo.

En el dispositivo quedan por comprobar los datos reales de la siguiente sincronización, la conservación efectiva de preferencias y mascotas, la respuesta física de botones y vibración, la autonomía y la legibilidad de la tinta electrónica.
