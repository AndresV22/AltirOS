# AltirOS 0.9.10-alpha.3 · Documentación técnica

[English](Documentacion-tecnica.md) | **Español**

## Estado compartido

V3 conserva los 6 bits del contador en la ranura. Los bytes 2 y 3 del registro 37 especifican la meta inicial y el reinicio. El espacio `altir103` guarda meta, opción de reinicio y día local por ID de paquete. Las operaciones 38–43 muestran contador, meta, fracción, progreso, imagen condicional y texto dinámico. Las actualizaciones permiten añadir esferas al final de los componentes existentes respetando sus ID. Estos registros requieren el firmware alpha.3.

## Fuentes del simulador

Edita simulator/index.html y los archivos que incluye. Las carpetas views y styles contienen la interfaz. Los controladores gestionan las entradas. Los componentes comparten las funciones de dibujo y la tipografía de píxeles. La carpeta berry interpreta el subconjunto de la API en JavaScript y empaqueta archivos V3. El reloj ejecuta Berry directamente. El simulador reproduce los botones y el estado. Los límites de memoria y los tiempos físicos requieren pruebas en el reloj.

Ejecuta `python3 simulator/build.py` para regenerar AltirOS.html y `python3 simulator/build.py --check` para verificarlo. El generador incluye los catálogos de idiomas y SDK/vasos.be. Ejecuta `python3 i18n/build.py` después de traducir el firmware.

## Aplicaciones Berry

Un paquete V3 puede incluir una única aplicación con script junto con esferas. Su componente V1 usa la operación 37, mínimo 0.9.10, un registro y un recurso ASCII terminado en cero. El SDK y el firmware comparten la gramática de Script10.h. Los 6 bits de estado pertenecen al paquete. Solo OK los guarda. Consulta la [API](SDK/API10.es.md).

## Localización en 0.9.9

El firmware 0.9.10-alpha.3 ocupa 1.650.046 bytes de programa y 58.448 de RAM global en Watchy v2.0 con Huge APP. La elección en NVS usa la clave independiente `altir02/lang99`. El valor 0 corresponde al inglés y el 1 al español. Si falta la clave o su valor es desconocido, se usa inglés. Los ciclos de suspensión conservan el identificador en memoria RTC. El arranque vuelve a asociar los nombres de días y meses sin guardar punteros en NVS.

El simulador y Studio usan `altir.language` en el almacenamiento del navegador. El portal del reloj selecciona sus páginas al atender cada solicitud. Los catálogos traducen los rótulos sin cambiar identificadores de aplicaciones ni el orden de sus opciones. Las fechas automáticas siguen la convención del idioma y las capas de fecha explícitas respetan su formato.

Para mantener los textos, edita [el catálogo del reloj](i18n/watch.en.json) o [el catálogo web](i18n/web.en.json) y ejecuta `python3 i18n/build.py`. Se regeneran las tablas y plantillas del firmware y el catálogo incrustado en AltirOS.html. El HTML funciona sin servidor ni archivos de idioma externos. Para incorporar otro idioma hay que añadir su catálogo, ampliar el generador y registrar su perfil en Locale99.h y locales99 del HTML. Conserva los índices persistidos. El formato bilingüe actual dispone de dos variantes y un idioma futuro puede reutilizar la base hasta que se amplíe el formato.

Ejecuta `python3 tests/run99.py` desde la raíz. Incluye las pruebas anteriores y verifica la preferencia con sustitutos de NVS y almacenamiento del navegador, las fechas y la importación y exportación de textos bilingües. Quedan pendientes las pruebas con el reloj y un teléfono reales.

## Plataforma y compilación

Watchy v2.0 con ESP32-PICO-D4, 4 MB de flash, acelerómetro BMA423 y pantalla monocroma de 200 × 200. La compilación de referencia usa el paquete de Espressif 4.0.0, partición Huge APP de 3 MiB sin OTA y velocidad de carga de 115200. El [manual](Manual.es.md) explica los controles y [LEEME](AltirOS/LEEME.es.md) la instalación.

Con las dependencias GxEPD2, Adafruit GFX, Time, DS3232RTC y Rtc_Pcf8563 instaladas, ejecuta desde la carpeta que contiene AltirOS.html

```sh
arduino-cli compile --fqbn esp32:esp32:watchy:Revision=v20,PartitionScheme=huge_app,UploadSpeed=115200 AltirOS
```

La compilación de la 0.9.7 ocupa 1.584.018 de 3.145.728 bytes de aplicación y 58.128 de 327.680 bytes de RAM estática. La RAM indicada no incluye las reservas dinámicas de TLS, WiFi o JSON. Rtc_Pcf8563 declara arquitectura AVR y genera una advertencia en ESP32.

## 0.9.8-beta.3 · Instalación y pruebas

Watchy v2.0 con Huge APP utiliza 1.604.146 de 3.145.728 bytes de programa y 58.504 de 327.680 bytes de RAM estática. La tabla CRC-32 de 16 entradas conserva el polinomio y el resultado. No se midieron tiempos ni consumo en el reloj.

El navegador compara los tres números de versión y comprueba el CRC de V1 y V3 declarativo. El firmware valida de nuevo el archivo y aplica SHA-256 a los módulos oficiales. Las escrituras exigen Host local y Origin igual a `http://192.168.4.1`. La red temporal sigue usando una clave aleatoria.

Desde la raíz del proyecto, ejecuta `python3 tests/beta98.py` con Python 3, Node.js y compiladores C y C++17. En Linux también hacen falta las bibliotecas de desarrollo de OpenSSL y zlib. Se prueban el lector de componentes, la validación del panel, los paquetes, los horarios, Berry y la recuperación del catálogo. El entorno local simula el almacenamiento. La conexión WiFi del teléfono, la pantalla y la suspensión requieren hardware.

## Migración de la 0.9.8-beta.2

La compilación para Watchy v2.0 con Huge APP ocupa 1.602.434 bytes de programa y 58.504 bytes de RAM global.

El formato V3 distingue los paquetes declarativos de tipo 4 y los módulos oficiales de tipo 3. Cumbre agrupa un componente V1 intacto. Mascota, Astro, 18 SEP y Tarot conservan su ABI RV32, manifiesto de componentes, recursos y permisos; la revisión del contenedor es 3 y la versión del paquete 2.0.0. Las ocho huellas de Hashes94.h reconocen las cuatro imágenes V2 antiguas y las cuatro V3 nuevas. No se ejecuta código RV32 de terceros.

Storage09.cpp migra los paquetes de fábrica presentes mediante el banco alternativo y el mismo identificador persistente. Los componentes declarativos externos no requieren migración. La actualización de Cumbre exige coincidencia byte a byte del componente anterior para proteger las modificaciones. Los registros de preferencias y el esquema de particiones permanecen compatibles. Se conserva Berry para Pulso y el trabajo de scripts residente.

El subtipo oficial se puede inspeccionar y validar con el SDK, y reconstruir con Plugins/modulos/build.py. Studio edita las esferas declarativas como Cumbre. Los módulos oficiales continúan desarrollándose en C++ por sus necesidades de datos y rendimiento.

## Studio de la 0.9.8-beta.1.1

La compilación para Watchy v2.0 y Huge APP ocupa 1.601.722 bytes de programa y 58.504 bytes de RAM global. El validador limita cada componente a 96 instrucciones, 240.000 píxeles de área acumulada y 8192 bytes. Son límites de trabajo y memoria. Las imágenes se empaquetan por filas.

[StudioWidgets.h](AltirOS/src/StudioWidgets.h) usa la hora civil para las barras y la fecha, y convierte a UTC para calcular la fase lunar. El dial analógico usa el minuto del día para situar ambas agujas y admite 32 a 200 píxeles de diámetro. La textura de 96 × 96 se comparte entre tamaños. Los indicadores se dibujan durante los refrescos ordinarios de la esfera. Las operaciones 13, 14 y 17 se calculan en C++ y los literales históricos de 13 y 14 siguen validándose. Pulso conserva el motor Berry.

La cabecera almacena la versión numérica 0.9.8. Las revisiones alfa y beta se distinguen por las instrucciones que reconoce el firmware. Un rechazo de dibujo, eventos o permisos puede indicar que el reloj usa una revisión anterior.

## Studio de la 0.9.8-beta.1

Studio se ejecuta dentro de AltirOS.html. Convierte las imágenes a un bit y usa las dimensiones de la fuente clásica Adafruit GFX. La licencia de los glifos se incluye en el HTML. El editor comprueba los límites del formato antes de descargar la esfera. La vista previa y los estados simulados se procesan en el navegador. El reloj dibuja los indicadores durante los refrescos habituales.

La compilación Watchy v2.0 con Huge APP ocupa 1.594.798 bytes de programa y 58.504 bytes de RAM global.

## SDK de la 0.9.8-alpha.3

[altiro.py](SDK/altiro.py) genera V3 y deriva permisos, máscaras de páginas, iconos compartidos y CRC de cada componente. [validar.cpp](SDK/validar.cpp) compila las reglas del firmware para V1 y V3 en un directorio temporal. Para V2 se compara SHA-256 con la entrada correspondiente de Hashes94.h. La salida se sustituye tras la validación en el mismo sistema de archivos. La instalación también depende del espacio y de la versión presente en el reloj.

El programa ocupa 1.594.486 bytes con Huge APP y utiliza 58.504 bytes de RAM global. La [guía del SDK](SDK/README.md) describe las capas y límites.

## Catálogo y horario de la 0.9.8-alpha.2

Con Huge APP el programa ocupa 1.594.486 de 3.145.728 bytes. Las variables globales ocupan 58.504 bytes. El tamaño de la RAM dinámica disponible en ejecución depende del paquete y los servicios activos.

El [formato V3](Plugins/Formato.md#v3-experimental-de-la-098-alpha2) usa una entrada de 24 bytes por paquete. En todas las versiones el bit 2 de flags indica desactivación y catalog.active identifica la ranura elegida más uno, o cero para una esfera interna. En V3 el bit 7 identifica el formato, los bits 3–4 cuentan aplicaciones y 5–6 cuentan esferas. El byte 21 almacena la selección interna en los dos bits inferiores y el contador en los seis superiores. Los registros previos ignoran ese byte. La orden web P utiliza el identificador y versión vigentes seguidos de un signo igual y dos dígitos de 00 a 63.

Schedule04 mantiene 40 bytes. Se usan los tres bytes finales para inicio, fin y marca 0xA7. Al cargar un registro anterior se conserva el modo y se inicializan los límites a 8 y 21. El reloj evalúa ambas horas inclusive y solo escribe al confirmar.

## API inicial de la 0.9.8-alpha.1

La compilación para Watchy v2.0 con Huge APP ocupa 1.589.934 bytes de aplicación y 58.488 bytes de RAM global. [La API de prueba](SDK/API-alpha.1.md) documenta las consultas y el dibujo de Estado. Se usa un programa residente y las filas se aplican después de que Berry termina correctamente. Las 16 combinaciones de estados pasaron en el banco local. Los cuatro indicadores se verificaron en el reloj. Pulso se probó localmente y queda pendiente la validación física.

## Componentes compartidos de la 0.9.7

La compilación añade 1660 bytes y conserva la RAM estática de la 0.9.6. Quedan 1.561.710 bytes de aplicación. El binario ocupa 1.589.328 bytes.

El [manifiesto CMP1](Plugins/Formato.md#paquetes-combinados-de-la-097) declara las dependencias de widgets del núcleo. Los recursos se comparten dentro del archivo. No hay referencias a otros paquetes instalados. La ranura sigue ocupando 24 bytes. El bit 6 identifica el tipo combinado. Activar habilita ambas entradas y seleccionar la esfera es una operación independiente. Desactivar o retirar limpia la selección en la misma transacción. El modo seguro omite ambas vistas.

La temperatura lee la caché del reloj y la iluminación lunar usa el cálculo del núcleo. Se añade una segunda expresión fija de Berry para el avance diario, con los mismos límites. No se añaden despertares ni conexiones. Las cifras de los apartados siguientes son históricas.

## Berry en la 0.9.6

La compilación añade 76.944 bytes de programa y 24 de RAM estática sobre la 0.9.5. Quedan 1.563.370 bytes de aplicación. El binario empaquetado ocupa 1.587.664 bytes. Las medidas posteriores de la auditoría 0.9.5 son históricas.

[Berry](AltirOS/src/berry/LICENSE) procede de la revisión 9f6fbc97da31881e12391b1c2812bd0b33500c12. El [perfil](tests/motores/perfil.py) y los [ensayos](tests/motores/README.md) documentan los límites. El gestor valida por coincidencia exacta el texto de la operación 13. El motor ejecuta la copia constante de la expresión y solo recibe el minuto del día. Se crea y destruye una VM por dibujo de este componente. No añade despertares. La cuota de 32 KiB se aplica a las asignaciones del motor, sin incluir pila nativa. Se corta la ejecución a los 16 controles de 1024 instrucciones.

El [registro físico](tests/motores/seguridad-watchy.csv) muestra 13 casos superados por el banco independiente. El pico de 32.156 B corresponde al agotamiento deliberado de la cuota. No representa el uso normal de Medianoche. Ejecutar `python3 tests/berry96.py` para validar el motor incluido y las restricciones de formato. La prueba integrada en el Watchy sigue pendiente.

## Auditoría 0.9.5

| Medida | 0.9.4 | 0.9.5 |
|---|---:|---:|
| Programa según Arduino CLI | 1.496.070 B | 1.505.414 B |
| RAM global estática | 58.064 B | 58.104 B |
| Margen de aplicación según compilador | 1.649.658 B | 1.640.314 B |

El archivo de aplicación .bin ocupa 1.510.720 B con su empaquetado. El reloj usa ESP.getSketchSize() y redondea los KiB. Se mantiene la tabla de particiones. Huge APP asigna 3.072 KiB de aplicación, 896 KiB SPIFFS, 20 KiB NVS, 8 KiB de datos OTA y 64 KiB de volcado. El resto corresponde a los 36 KiB iniciales reservados.

La compilación añade 9.344 bytes de programa y 40 bytes estáticos respecto a la 0.9.4 modular. Las copias de instalación están incluidas en esa medida. Queda medir picos de RAM y autonomía física.

## Recuperación de la 0.9.5

El primer arranque con un catálogo válido comprueba la réplica y la escribe si falta o difiere. Cada cambio de filas se prepara en el banco alterno. Se verifica antes de publicar los metadatos en NVS. Después se replica el índice en el banco anterior. Los cambios que solo seleccionan otra esfera actualizan NVS. Una interrupción durante la réplica puede dejar una única copia actual. El próximo arranque intentará repararla. Solo se acepta un banco cuyo tamaño y CRC coincidan con los metadatos publicados. El mecanismo no restaura archivos individuales dañados ni reconstruye NVS.

Si falta catalog94 y aún existen bancos del índice, se bloquean los cambios. La limpieza utiliza un mapa de 448 bytes y requiere completar el listado antes de borrar. El portal envía cada orden como operación, posición, dos puntos e identificador con versión, por ejemplo `X0:mascota@1.0.0`. Véase el [informe de revisión](INFORME-REVISION-0.9.5.md).

Recovery95.h limita la limpieza a los nombres canónicos de bancos de AltirOS sin referencia en el índice de un volumen verificado. Rescue95.h controla la navegación y las confirmaciones. El restablecimiento completo elimina datos de AltirOS por clave y no formatea toda la flash. No es una operación atómica frente a cortes de alimentación.

El marcador de arranque en RTC_NOINIT se arma en cada despertar y se limpia antes del sueño profundo. Cuenta pánicos y reinicios por watchdog consecutivos, sin escritura periódica de preferencias. El modo seguro omite la ejecución de módulos, la instalación automática y las esferas externas. El usuario puede operar el gestor y conservar los paquetes.

La lectura validada evita repetir el CRC en el dibujo declarativo. Los paquetes de formato 2 conservan la verificación SHA-256. Tarot sigue siendo el mayor y necesita una reserva contigua para el paquete además de la máquina de ejecución. Medir en el dispositivo los mínimos del heap, el tiempo de SPIFFS y el consumo de cada esfera antes de atribuir mejoras de autonomía.

### Prueba local reproducible

Desde la raíz ejecuta `python3 tests/storage95.py`. Requiere C++17, zlib y CommonCrypto en macOS u OpenSSL en Linux. El banco sustituye NVS y SPIFFS en un directorio temporal. Comprueba memoria ajena, preinstalación, archivos inválidos, falta de espacio, publicación interrumpida, eliminación, recuperación de una copia y bloqueo de ambas. No accede al dispositivo.

## Paquetes preinstalados

El instalador usa cinco copias comprimidas de la carpeta Plugins. Al arrancar descomprime una a la vez con miniz, valida el contenido y publica el archivo junto con el bit de instalación en el índice. Prepara automáticamente una partición SPIFFS con la dirección y el tamaño esperados si todos sus bytes son FF. Una memoria ocupada que no pueda montarse queda protegida. En una partición montada sin marca se pide verificar Archivos. Si falta espacio o falla la instalación, revisa Archivos y el catálogo antes de continuar.

Cumbre se activa si no hay otra esfera externa en uso. Los otros cuatro archivos se instalan desactivados. No se sobrescribe un identificador existente. Tras una instalación correcta, quitar un archivo conserva la marca de preinstalación. El borrado total de flash también elimina esas marcas. Cambiar ALTIR_PREINSTALL a 0 en Factory94.h excluye las copias de instalación de las siguientes compilaciones.

Machine94.h interpreta RV32IM con memoria de programa de solo lectura, pila de 8 KiB, copia de estado y un máximo de tres millones de instrucciones por llamada. Run94.h comparte la lectura entre una tecla y el dibujo del mismo despertar. El núcleo conserva el modelo de estado, los identificadores históricos, los iconos y los cálculos compartidos por otras esferas. Las aplicaciones, la navegación propia y los recursos de dibujo se cargan de archivos externos. Los nombres y edades sobreviven a la desactivación. El simulador web reproduce las pantallas con JavaScript.

Los módulos del formato 2 se validan contra las cuatro huellas compiladas. La validez de formato 1 depende de su estructura y CRC. [Formato y generación](Plugins/Formato.md).

## Gestión local de paquetes

Ajustes → Plugins recorre las ranuras ocupadas, incluidas las aplicaciones desactivadas. Comparte las órdenes A, D y X del gestor web. Solo una pulsación corta de OK sobre Eliminar en la confirmación ejecuta X. La navegación consulta el catálogo en memoria. Las pruebas locales con almacenamiento simulado cubren reactivación, conservación del conteo, cancelación, borrado, retorno a la esfera integrada y catálogo vacío.

## Aplicaciones declarativas de la 0.9.4

Las entradas miden 24 bytes. Los bits 0 a 5 indican inversión, aplicación, desactivación, contador, paso de cinco y módulo con esferas. Los contadores usan dos bytes de memoria RTC por posición físicamente posible. Su contenido se reinicia al perder alimentación.

El menú combina nueve funciones básicas y los cuatro módulos opcionales con aplicaciones declarativas a partir del identificador 17. Los atajos y el orden configurable conservan los ID históricos. El recorrido de menú no reserva una lista de tamaño variable en la pila.

Se probaron navegación, actualización del contador, inversión, almacenamiento de opciones, desactivación y borrado en un banco local con NVS y SPIFFS simulados. Quedan pendientes montaje físico, latencia de botones, autonomía y uso de RAM en hardware.

## Selector de la 0.9.3

El selector omite los ID retirados 5 y 13 y las esferas de paquetes desactivados. Desde la alfa 2 se reservan tres posiciones de navegación por ranura, omitiendo las que carecen de esfera habilitada. Minimal siempre está disponible.

LCD093.h dibuja HH:MM mediante segmentos biselados con una máscara por cifra. Las variantes externas Principal y Clásica usan la operación 11. No requieren fuentes adicionales ni refrescos por segundo.

## Preferencias web

GET /perfil devuelve ciudad, SSID, UTC y coordenadas resueltas sin exponer la contraseña. Una contraseña vacía conserva la clave con el mismo SSID. GET /datos devuelve los 31 campos de diseño. El portal recarga ambos formularios en pageshow. La personalización se aplica al salir con Atrás. Se probaron los scripts con un formulario y respuestas simulados.

## Gestor de esferas

Portal092.h sirve GET /plugins y GET /catalogo. La respuesta JSON se envía por fragmentos. POST /plugins acepta un binario de hasta 65.535 bytes o una orden seguida del índice decimal. A activa, D desactiva, I invierte, S cambia el paso, P guarda el contador V3 y X elimina. El servicio comprueba el origen y el tipo de contenido.

Index94.h importa el registro plugins92 de NVS. La primera escritura publica dos tipos de datos. SPIFFS contiene el catálogo en bancos alternos y NVS conserva en catalog94 el banco activo, CRC, número de posiciones, esfera seleccionada y marcas de instalación. El firmware relee el índice antes de publicarlo. Las primeras 32 posiciones caben en la caché RTC. Para catálogos mayores se reserva RAM y se recarga el índice al despertar. Volver al firmware antiguo no sincroniza el catálogo.

La capacidad depende de SPIFFS y de la RAM disponible. La cota defensiva se deriva del tamaño físico de la partición y del mínimo de dos páginas de 256 bytes por archivo. No supone que puedan instalarse tantos paquetes. El panel toma el 75 % de la capacidad útil, resta el uso, 8 KiB y margen para ambos índices. Al bajar de 64 KiB disponibles avisa sin bloquear los archivos pequeños.

Cumbre se valida y carga como cualquier esfera de formato 1. PluginView091.h dibuja el paquete seleccionado. La vista previa usa un lienzo de 200 × 200 píxeles.

El cronómetro calcula centésimas con división entera del tiempo transcurrido en milisegundos. Para reducir el efecto de la duración de la pulsación se usa la muestra previa a la espera de liberación del botón. No hay refrescos cada 10 ms.

Las pruebas locales del gestor utilizaron archivos temporales y sustitutos de SPIFFS y NVS. Se ejercitaron instalación, cambio de tono, activación, recarga, actualización, rechazo de archivos alterados, espacio insuficiente, fallo de guardado, desactivación y borrado. La comunicación desde el teléfono y el consumo real requieren pruebas físicas.

Audit081.h usa el monitor local del heap de ESP-IDF para memoria interna de 8 bits. Conserva en memoria RTC el menor valor por operación desde el arranque. El portal incluye inicio, manejo de peticiones, QR y cierre. HTTPS comprende la petición y su limpieza, sin el análisis JSON posterior. El dibujo incluye paint fuera del portal. Los mínimos no se suman. El registro audit081 ocupa 40 B de memoria RTC.

La vista previa con franja reutiliza el lienzo de 200 × 200 a un bit. El recorrido ascendente evita sobrescribir filas aún pendientes de lectura. Se elimina una reserva temporal de 5.000 B. En la 0.9.1 se compararon 520 salidas de vista previa del banco de pruebas local con la 0.9.0, píxel a píxel, sin diferencias. Son 13 esferas, 20 combinaciones de personalización y 2 temas.

En el portal se limita la lectura del RTC a una por segundo. Una alarma pendiente permite seguir usando el QR y se presenta al cerrar la red. El temporizador se revisa cada 250 ms durante el portal. La prueba de descarga toma las muestras que ya se realizan al despertar y guarda el resultado final en run081. No introduce despertares periódicos ni escrituras adicionales por muestra.

La referencia física de autonomía y los mínimos de RAM están pendientes de medición. Sigue el protocolo del [manual](Manual.es.md). La captura usa valores de prueba. No se ha instalado la versión en el dispositivo.

## Arquitectura y almacenamiento 0.9.2

Modules09.h mantiene 17 identificadores estables para los módulos integrados, incluidos los que se abren desde Ajustes. Builtin09.h conecta apertura, entrada y dibujo. El núcleo conserva suspensión, avisos, atajos y escritura de preferencias. Las subpantallas compartidas mantienen su navegación interna. El registro es estático y los recursos permanecen en el firmware.

Storage09.cpp monta SPIFFS al consultar Archivos, gestionar paquetes o dibujar una esfera externa y lo desmonta al terminar. Solo admite la partición spiffs sin cifrar en 0x310000 de 0xE0000 bytes. Si falla el montaje, comprueba la región completa en bloques de 1024 bytes antes de permitir la preparación inicial. Un solo byte distinto de 0xFF o un error de lectura impiden formatear. No se programa trabajo periódico adicional.

En la preparación inicial o con OK se escribe altir09.tmp, se cierra y relee, se renombra a altir09.id y se verifica tras volver a montar. Una marca temporal completa puede recuperarse con OK. Un registro parcial o incompatible queda protegido. Esta prueba comprueba una marca pequeña y no garantiza la recuperación ante cualquier corte. El margen estimado es max(0, total × 3/4 − usado). Los 896 KiB asignados incluyen el coste interno de SPIFFS.

El banco local simuló el controlador de particiones y usó archivos temporales para probar lectura, espacio insuficiente, fallo de montaje, disposición incorrecta, marca pendiente y conflicto. El reloj informó de 1 KiB ocupado de 816 KiB tras inicializar en la 0.9.1. Se mantiene Huge APP. La medición no incluye una prueba de apagado durante una escritura.

## Módulos y flujo de ejecución

| Archivo en AltirOS | Responsabilidad |
|---|---|
| AltirOS.ino | Lee el motivo de activación, procesa avisos y pulsaciones, coordina red, dibujo y suspensión |
| src/State.h, Plugins/modulos/Pets.h, src/Daily.h | Estado, mascotas, historial y orden del menú |
| src/Navigation.h, Interface.h, Icons.h | Selección, retorno, accesos directos e iconos. La bandera usa un dibujo de 36 × 24 píxeles |
| src/TimeTools.h, TimeActions.h, TimerAlert.h, TimeViews.h | Temporización, alarmas, interrupción de los pulsos y presentación |
| src/Online.cpp, Online.h, OnlineViews.h, PortalQR.h | Portal HTTP local, QR, perfil, NTP, geocodificación y clima |
| src/Astronomy.h, Plugins/modulos/Astro.cpp | Iluminación compartida y módulo de astronomía |
| src/Steps.cpp, DailyViews.h | Sensor, actividad y estimaciones de batería |
| src/Views.h, ExtraFaces.h | Selección del dibujo y esferas |

La esfera se actualiza por minuto o pulsación. Las demás pantallas vuelven al inicio tras 120 segundos de inactividad excepto WiFi y su portal. Al vencer el temporizador, due04 marca el final antes de emitir los pulsos. Si Timer sigue abierto se repinta una vez tras la secuencia. Una pulsación durante la alerta se consume al silenciarla. El siguiente OK vuelve a iniciar la duración guardada.

## Compatibilidad de datos

El espacio de preferencias altir02 mantiene state, prefs03, daily05, schedule04 y profile06. Para actualizar conserva el esquema de particiones y desactiva el borrado de flash. La tabla menu08 conserva los identificadores anteriores y cambia su orden visual a 0, 9, 10, 11, 12, 4, 13, 14, 1, 5, 6, 16, 2. Los índices 3, 7, 8 y 15 siguen siendo accesibles desde Ajustes y por atajo. La máscara de visibilidad conserva sus posiciones.

Forecast06 incorpora tres registros Day08 y una marca de disponibilidad. La caché weather92 incorpora la máxima y mínima del índice diario 0. Los índices 1 a 3 conservan el pronóstico. Sincroniza de nuevo después de actualizar o volver a una versión anterior. La actualización reinicia contadores en curso. Las preferencias de red siguen almacenadas en el dispositivo. Evita compartir volcados de flash.

## Tarot y personalización

Arcana.h contiene 22 ilustraciones de 152 × 152 a un bit (63.536 bytes en total), títulos y lecturas. Plugins/modulos/Tarot.cpp dibuja la galería. La tarjeta diaria usa el número de día civil multiplicado por siete más tres, módulo 22. Cada carta aparece una vez por ciclo. La esfera ocupa el índice 12 y la aplicación el 16. La visibilidad de Tarot reutiliza el bit 15 de WiFi, ahora dentro de Ajustes. Si habías ocultado WiFi anteriormente, habilita Tarot en Menú visible.

Style.h define un registro de 31 bytes. Incluye orden de menú, opciones por esfera, esfera, carta y atajos. Studio.h sirve el editor local sin dependencias externas. El portal expone GET /estilo, GET /datos y POST /guardar. La configuración se codifica con letras y se valida antes de aplicarla al cerrar el portal. La clave look08 conserva la personalización en altir02. La esfera y los atajos se recuperan de state y prefs03. Para volver a una versión previa selecciona primero una esfera y atajos que existan en ella.

La franja opcional usa un lienzo monocromo temporal de 5.000 bytes. Si falla la reserva se muestra la esfera sin franja. Se ensayaron las 22 selecciones, los 20 estilos por esfera, la navegación, el cambio de orden y el restablecimiento en pruebas locales. Falta verificar el portal desde el teléfono y la pantalla física.

## Pronóstico

La consulta HTTPS a [Open-Meteo](https://open-meteo.com/en/docs) utiliza timezone=auto y forecast_days=4. Los campos diarios son temperature_2m_min, temperature_2m_max, weather_code y precipitation_probability_max. El índice 0 corresponde a hoy. Se guardan los índices 1 a 3. Se comprueban números finitos, rangos y el orden de temperaturas. Un pronóstico incompleto deja disponibles las condiciones actuales. Las fechas se calculan desde la fecha local de descarga y se señala si ha pasado el día. No hay descargas periódicas en segundo plano.

## Verificación

Se compiló para Watchy y se probaron navegación, visibilidad, retorno de submenús, repetición del temporizador, interrupción de pulsos, cambio de fecha y análisis de JSON con datos de prueba. [Pantallas](Pantallas.png) muestra el renderizado del firmware con valores simulados. AltirOS.html es una implementación independiente con clima de ejemplo.

En el dispositivo quedan por comprobar los datos reales de la siguiente sincronización, la conservación efectiva de preferencias y mascotas, la respuesta física de botones y vibración, la autonomía y la legibilidad de la tinta electrónica.

## Compilar un paquete

[Instalación](README.es.md#instalación-en-el-reloj) · [Historial](CHANGELOG.es.md) · [Hoja de ruta](AltirOS-Hoja-de-ruta-y-plugins.es.md) · [Selección de idioma](AltirOS/src/Locale99.h)

```sh
python3 SDK/altiro.py compilar SDK/brisa.json
```

Revisa [el código fuente](SDK/brisa.json) y carga [el archivo generado](SDK/brisa.altiro) en el simulador. Prueba Brisa y Ritmo por separado. Para actualizar conserva el identificador y aumenta la versión. Usa un identificador diferente para instalar una variante junto al original.
