# Esferas .altiro · formato experimental 1

Cumbre es un paquete binario declarativo de 1.941 bytes. El núcleo interpreta instrucciones acotadas y entrega los datos autorizados. Las esferas carecen de acceso directo a memoria, red, almacenamiento o GPIO. CRC-32 detecta alteraciones accidentales. La autenticación de autores queda pendiente.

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
| 14, 15 | Cantidad de instrucciones de 1 a 48 y reservado a cero | 12, 0 |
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

Escala de 1 a 6 con celdas de 6 × 8 píxeles. Lienzo de 200 × 200, origen arriba a la izquierda. Se rechazan permisos desconocidos, recursos fuera del paquete, operaciones incompatibles, dimensiones inválidas y áreas acumuladas superiores a 120.000 píxeles. El diseño debe prever posibles superposiciones. El motor valida antes de dibujar. En caso de error muestra la hora de respaldo y permite salir a Esferas.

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

BerryMinutes requiere permiso 1, versión mínima declarada 0.9.6, escala 1 a 6 y espacio para cuatro dígitos. Solo se admite una operación por paquete. El campo b contiene la longitud y el desplazamiento apunta al texto ASCII exacto `return 1440-minute` sin terminador. El reloj valida el texto y ejecuta su propia copia revisada. Ver [generador de Medianoche](medianoche.py).
