# Esferas .altiro · formato experimental 1

Cumbre contiene un componente declarativo V1 de 1.941 bytes. A partir de beta 2 se distribuye dentro de un contenedor V3 de 1.984 bytes. El núcleo interpreta instrucciones acotadas y entrega los datos autorizados. Las esferas carecen de acceso directo a memoria, red, almacenamiento o GPIO. CRC-32 detecta alteraciones accidentales. La autenticación de autores queda pendiente.

## Probar y modificar

1. Desde la carpeta de la versión, ejecuta `python3 Plugins/cumbre.py`. El generador usa la biblioteca estándar y sustituye `Plugins/Cumbre.altiro` y `AltirOS/src/FactoryData94.h`. Haz una copia si quieres recuperar el diseño original.
2. Abre `AltirOS.html` y selecciona Pruebas → Plugins de esfera. Carga el archivo generado para una vista previa temporal. «Probar Cumbre» restaura la versión incluida en el HTML. La tipografía del navegador es aproximada.
3. Por ejemplo, en el generador cambia `draw(3,13,37,6)` por `draw(3,27,39,5)` para reducir la hora. Vuelve a generar y previsualizar el paquete antes de compilar. Arduino incorpora el encabezado al recompilar. Desde la 0.9.2 puedes instalar el archivo desde el teléfono siguiendo el [manual](../Manual.md). Incrementa la versión del paquete al actualizar un identificador existente.

## Manifiesto binario

Usa enteros sin signo, little endian, posiciones desde cero y un máximo de 8.192 bytes. Los primeros 32 bytes corresponden al manifiesto.

| Posición | Campo | Cumbre |
|---|---|---|
| 0–3 | Firma de formato ASCII | ALTR |
| 4, 5 | Versión de formato y tipo de esfera | 1, 1 |
| 6 | Permisos combinables. Reloj 1, batería 2, actividad 4 | 7 |
| 7 | Eventos admitidos. Se exigen los cuatro | 15 |
| 8–10 | Versión mínima de AltirOS, mayor, menor y parche | 0, 9, 1 |
| 11–13 | Versión del paquete, distinta de 0.0.0 | 1, 0, 0 |
| 14, 15 | Cantidad de instrucciones de 1 a 96 y reservado a cero | 12, 0 |
| 16–31 | Identificador de 1 a 15 caracteres, inicial a–z, resto a–z, cifras o guion. Relleno nulo | cumbre |

Siguen las instrucciones, los recursos concatenados y cuatro bytes de CRC-32 IEEE de todo lo anterior, compatible con zlib.crc32.

## Instrucciones

Cada registro ocupa ocho bytes. Los seis primeros son operación, máscara de eventos, X, Y, A y B. Los dos últimos indican el desplazamiento desde el comienzo de los recursos, o cero para operaciones sin recurso. La máscara combina apertura o retorno automático (1), cambio de minuto (2), dibujo tras botón (4) y vista previa (8). El bit 128 invierte la tinta de esa instrucción. Los bits 16, 32 y 64 quedan reservados. Cada pantalla comienza vacía y se procesa en orden. La hora debe estar presente en los cuatro eventos. El núcleo decide cuándo refrescar y conserva el control de botones y suspensión.

| Operación | Datos | A, B |
|---|---|---|
| 1 | Rectángulo relleno | ancho, alto |
| 2 | Texto ASCII imprimible | escala, bytes |
| 3 | Hora HH:MM | escala, 0 |
| 4 | Día y fecha abreviada | escala, 0 |
| 5 | Porcentaje de batería | escala, 0 |
| 6 | Pasos o dos guiones si faltan datos | escala, 0 |
| 7 | Imagen de 1 bit, filas alineadas a bytes, bit alto primero, cero transparente | ancho, alto |
| 8 | AM o PM en modo de 12 horas | escala, 0 |
| 9 | Meta de pasos | escala, 0 |
| 10 | Barra de pasos respecto a la meta | ancho, alto |
| 11 | Hora LCD de siete segmentos HH:MM | 174, 49 |

La operación 11 requiere el permiso de reloj y AltirOS 0.9.3 como mínimo. Cubre los mismos eventos que la operación 3. Ejecuta `python3 Plugins/digitales.py` para regenerar Principal y Clásica.

Escala de 1 a 12 con celdas de 6 × 8 píxeles. Lienzo de 200 × 200, origen arriba a la izquierda. Se rechazan permisos desconocidos, recursos fuera del paquete, operaciones incompatibles, dimensiones inválidas y áreas acumuladas superiores a 240.000 píxeles. El diseño debe prever posibles superposiciones. El motor valida antes de dibujar. En caso de error muestra la hora de respaldo y permite salir a Esferas.

## Aplicaciones desde 0.9.4

El tipo del byte 5 es 2 para aplicaciones. Se conserva la cabecera ALTR de 32 bytes y el formato de ocho bytes por instrucción. El byte 7 permanece en 15. El byte 15 selecciona el modo.

| Valor | Comportamiento |
|---|---|
| 1 a 4 | Número de páginas. La máscara de cada operación usa los bits 1, 2, 4 y 8 para las páginas primera a cuarta. Se debe cubrir cada página declarada sin incluir páginas adicionales. |
| 129 | Contador de una página. Requiere la operación 12 para dibujar cuatro cifras. A indica escala y B vale cero. Arriba suma y Abajo resta según el paso guardado. |

Se mantienen los permisos y límites de dibujo. Una aplicación puede omitir la hora. El identificador comparte espacio con las esferas y la actualización debe mantener el tipo y el modo contador. El catálogo crece según el espacio disponible. Para generar ambos ejemplos ejecuta `python3 Plugins/aplicaciones.py` desde la raíz.

## Formato 2 · Aplicación con una o dos esferas

El formato 1 se conserva para paquetes declarativos. La variante 2 usa el encabezado ALTR, versión 2 en el byte 4 y tipo 3 en el byte 5. El byte 6 incluye ubicación en el bit 3 para Astro. El byte 14 identifica una de las cuatro compilaciones admitidas. Los bytes 32 a 39 declaran el ID histórico de aplicación, cantidad de esferas, dos ID de esfera, uso de preferencias y estado de mascota, y dos ceros. El contenido interpretado empieza en 40. El archivo completo debe coincidir con la huella SHA-256 incluida en el firmware. El máximo es 65.535 bytes.

Esta primera variante admite exclusivamente Mascota, Astro, 18 SEP y Tarot. Cada una entrega su interfaz y recursos a un intérprete RV32IM con acceso acotado a dibujo, fecha y cálculos. La configuración y la selección se integran mediante los ID reservados en el núcleo. No hay soporte abierto para código de terceros ni para aplicaciones arbitrarias en el mismo archivo.

Para regenerar usa `python3 Plugins/modulos/build.py` con el compilador de Espressif esp-rv32 2512. Si está fuera de Arduino en macOS, define `RV_PREFIX` con la ruta al prefijo `riscv32-esp-elf-`. Se actualizan paquetes, huellas, copias comprimidas y simulador. Cambiar el binario requiere recompilar el firmware y revisar las versiones instaladas. Las cuatro aplicaciones ya vienen generadas.

## Operación 13 en 0.9.6

BerryMinutes requiere permiso 1, versión mínima declarada 0.9.6 o 0.9.7, escala 1 a 6 y espacio para cuatro dígitos. Desde la beta 1.1 se pueden combinar estas operaciones. El campo b contiene la longitud y el desplazamiento apunta al texto ASCII exacto `return 1440-minute` sin terminador. El reloj valida el texto y ejecuta su propia copia revisada. Ver [generador de Medianoche](../tests/fixtures/medianoche.py).

## Paquetes combinados de la 0.9.7

El formato 1, tipo 4, requiere la versión mínima 0.9.7. El byte 15 declara de 1 a 4 páginas. El contador especial 129 queda reservado a apps independientes. Tras las instrucciones se añaden ocho bytes antes de los recursos. Los desplazamientos de texto, scripts e imágenes se cuentan desde el final del manifiesto.

| Bytes relativos | Significado |
|---|---|
| 0–3 | ASCII CMP1 |
| 4 | Número de páginas igual al de la cabecera |
| 5 | Permisos iguales a la cabecera. Reloj 1, batería 2, actividad 4, clima almacenado 8 |
| 6–7 | Máscara little endian exacta de widgets usados. Bit igual a operación menos uno, excluyendo rectángulo, texto y mapa de bits |

El segundo byte de cada instrucción mantiene el bit 7 de inversión. Los bits 4–6 indican destino. El valor 0 usa la máscara inferior para elegir páginas de app. El valor 16 la usa para los eventos de esfera. El valor 32 comparte la instrucción entre las páginas elegidas y todos los eventos de esfera. La hora debe cubrir los cuatro eventos y cada página debe tener contenido.

La operación 14 requiere reloj y la expresión literal `return minute*100/1440`. Desde la beta 1.1 este cálculo se ejecuta de forma nativa. La operación 15 reserva seis caracteres para la temperatura (permiso 8) y la 16 cuatro para la iluminación lunar (permiso 1). Las tres también se pueden usar en esferas o apps independientes con mínimo 0.9.7. Consulta [el generador de Horizonte](../tests/fixtures/horizonte.py).

## V3 experimental de la 0.9.8-alpha.2

[duo.py](../tests/fixtures/duo.py) reproduce [Duo.altiro](../tests/fixtures/Duo.altiro) con Python 3. V3 agrupa componentes declarativos V1. Los programas Berry siguen limitados a los admitidos por el firmware. Los iconos pueden compartir almacenamiento. El paquete completo mide como máximo 65.535 bytes, incluido su CRC-32 final. Todos los enteros multibyte se guardan en orden little endian.

| Bytes | Contenido |
|---|---|
| 0–7 | ALTR, formato 3, tipo 4, unión exacta de permisos de los componentes y eventos 15 |
| 8–13 | Versión mínima 0, 9, 8 o 0, 9, 9 y versión del paquete en tres bytes, distinta de cero |
| 14–15 | Número de aplicaciones y de esferas, de 0 a 3 de cada clase y al menos un componente |
| 16–31 | Identificador V1 de hasta 15 caracteres y relleno de ceros |
| 32 | Valor inicial del contador del paquete, de 0 a 63 |
| Desde 33 | Seis bytes por componente, primero aplicaciones y luego esferas |

Cada entrada contiene tres enteros de 16 bits que indican posición absoluta del componente, longitud y posición del icono. Cero en el último campo usa el icono genérico. Tras la tabla se escribe cada componente V1 completo con CRC propio, seguido de su icono nuevo de 32 × 32 a un bit, 128 bytes por filas con el bit más significativo a la izquierda. También se puede apuntar al icono de una entrada previa. No se admiten huecos, identificadores repetidos dentro del paquete ni paquetes anidados.

La actualización conserva el contador y la esfera elegida si el identificador del paquete coincide, la versión aumenta y se mantienen los tipos, el orden y los identificadores de los componentes. El contador se comparte entre componentes de tipo contador del mismo paquete. No se admite almacenamiento arbitrario de scripts.

## Indicadores de la beta 1

Las instrucciones 19, 20, 21 y 22 dibujan alarma habilitada, cronómetro en marcha, temporizador en marcha y señal horaria habilitada. Solo se aceptan en esferas con permiso de reloj y versión mínima 0.9.8. A indica escala de 1 a 4. B y el desplazamiento valen cero. Cada indicador ocupa 8 × 8 píxeles multiplicados por la escala. Si está inactivo deja visible el fondo. Requieren la beta 1 o posterior aunque la cabecera solo almacena la versión numérica.

## Elementos de esfera de la beta 1.1

Las operaciones nuevas usan desplazamiento cero. El orden de los formatos de fecha, hora e iconos coincide con las listas del [SDK](../SDK/README.md#opciones-de-esfera-desde-beta-11), empezando por cero. Los archivos declaran 0.9.8 como versión mínima numérica.

| Operación | A y B | Permisos |
|---|---|---|
| 23 | Diámetro y relleno 0 o 1 | Ninguno |
| 24 | Escala y hemisferio 0 sur o 1 norte | Reloj |
| 25 | Escala e índice del icono | Batería para el índice 0 |
| 26 | Escala e índice de fecha | Reloj |
| 27 | Escala e índice de hora. En LCD A vale 174. El índice 5 solo imprime AM/PM. | Reloj |
| 28 | Ancho y alto de la barra de batería | Batería |
| 29 a 34 | Ancho y alto para día, semana, mes, año, iluminación lunar y hora, respectivamente | Reloj |

La operación 35 cuenta como hora en los eventos de la esfera y requiere permiso de reloj. A es el diámetro de 32 a 200 píxeles. Los bits 0 y 1 de B seleccionan 0, 4, 12 o 60 marcas. Los bits 2 y 3 seleccionan manecillas finas, clásicas o con contrapeso, con el valor 3 reservado. El bit 4 activa el borde. Los bits superiores deben valer cero.

Los indicadores 19 a 22 admiten escalas hasta 12 desde esta revisión. El dispositivo valida los límites geométricos de cada capa.

## Módulos oficiales V3 desde beta 2

El subtipo 3 de V3 mantiene la estructura del módulo oficial V2. Los bytes 4 y 10 pasan a 3 y 8, y la versión del paquete pasa de 1.0.0 a 2.0.0. El identificador, la descripción de las pantallas y el binario desde el byte 40 permanecen iguales. El validador utiliza SHA-256 de todo el archivo según su formato y número de módulo. Las huellas oficiales V2 se mantienen para la actualización de instalaciones existentes. Las huellas aprobadas se mantienen en AltirOS/src/Hashes94.h. Tanto build.py como migrate.py comprueban las imágenes antes de publicar los módulos. Si la compilación produce bytes distintos, revisa las fuentes y la cadena de compilación antes de aprobar otra huella.

Los paquetes V3 declarativos de tipo 4 siguen usando su tabla de componentes y CRC-32. Cumbre es un contenedor de este tipo con una sola esfera V1.

## Operación 36 · Texto bilingüe de 0.9.9

Un componente V1 de tipo 1 o 2 puede incluir esta operación desde la 0.9.9. El campo a indica la escala y b la longitud total del recurso, de 3 a 67 bytes. El recurso contiene texto inglés, un único separador NUL y texto español sin terminador final. Cada texto contiene de 1 a 33 bytes ASCII imprimibles. El área se calcula con la mayor longitud. No requiere permisos. El contenedor V3 debe declarar como mínimo la versión de sus componentes. La operación 2 sigue representando texto fijo.
