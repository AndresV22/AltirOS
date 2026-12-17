# Esferas .altiro · formato experimental 1

Cumbre es un paquete binario declarativo de 1.941 bytes. El núcleo interpreta instrucciones acotadas y entrega los datos autorizados. Las esferas carecen de acceso directo a memoria, red, almacenamiento o GPIO. CRC-32 detecta alteraciones accidentales. La autenticación de autores queda pendiente.

## Probar y modificar

1. Desde la carpeta de la versión, ejecuta `python3 Plugins/cumbre.py`. El generador usa la biblioteca estándar y sustituye `Plugins/Cumbre.altiro` y `AltirOS/src/Cumbre091.h`. Haz una copia si quieres recuperar el diseño original.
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
