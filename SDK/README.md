# Crear plugins para AltirOS · 0.9.8-alpha.3

El SDK convierte una descripción JSON en un archivo V3 que se instala desde el teléfono. Para probar el resultado directamente, descarga [brisa.altiro](brisa.altiro). Incluye la esfera Brisa y la aplicación Ritmo.

## Primer proyecto

Abre una terminal en la raíz del proyecto, donde está AltirOS.html. Necesitas Python 3.9 o superior y el comando `c++` con soporte para C++17. En macOS se incluye en las herramientas de línea de comandos de Xcode, disponibles mediante `xcode-select --install`. Mantén juntas las carpetas SDK y AltirOS porque el validador usa las cabeceras del firmware.

```sh
python3 SDK/altiro.py crear aurora.json
python3 SDK/altiro.py compilar aurora.json
python3 SDK/altiro.py validar aurora.altiro
python3 SDK/altiro.py inspeccionar aurora.altiro
```

1. **Crear** copia la plantilla y adapta los identificadores al nombre del archivo. Si el archivo ya existe, elige otro nombre.
2. **Compilar** genera el paquete junto al original. Puedes elegir otra ruta con `-o salida.altiro`. Cada compilación válida sustituye la salida anterior.
3. **Validar** comprueba el archivo. **Inspeccionar** añade el tamaño, la versión y, en V3, las entradas y los permisos. Ambas órdenes aceptan V1, V2 oficial y V3.
4. Abre AltirOS.html, entra en **Pruebas** y carga aurora.altiro. En **Esferas** busca aurora. En el menú abre aurora-app y cambia de página con las flechas. Para repetir la importación, elimina el paquete del simulador o recarga la página.
5. Sigue las [instrucciones de instalación desde el teléfono](../Manual.md#gestionar-plugins-desde-el-reloj). Para actualizar un paquete instalado aumenta la versión, por ejemplo de `[1,0,0]` a `[1,0,1]`. Conserva el identificador y el orden de los componentes de cada tipo.

## Editar el diseño

Abre [brisa.json](brisa.json) como referencia. Prueba a cambiar PASOS por HOY y a bajar la escala de la hora de 6 a 5. Las coordenadas cuentan píxeles desde la esquina superior izquierda, con x hacia la derecha e y hacia abajo. Las capas se dibujan en orden. Usa `"inverso":true` para dibujar en el color del fondo sobre un rectángulo relleno.

Cada proyecto contiene `id`, `version` (tres enteros de 0 a 255, al menos uno positivo) y `componentes`. El campo opcional `contador` establece el valor inicial de 0 a 63. Los identificadores empiezan por una letra minúscula y admiten hasta 15 letras ASCII minúsculas, números o guiones.

- Una **esfera** usa `"tipo":"esfera"` y una lista `capas` que debe incluir hora o lcd. El reloj la actualiza al cambiar de minuto.
- Una **aplicación** usa `"tipo":"app"` y `paginas`, una lista de una a cuatro listas de capas. El campo opcional `icono` recibe 32 cadenas de 32 caracteres. Cada # enciende un píxel y cada punto lo deja libre.
- Cada capa lleva `tipo`, `x` e `y`. Los textos y datos usan `escala` de 1 a 6, con 2 como valor inicial. Cada carácter reserva 6 × 8 píxeles multiplicados por la escala.

| Tipo | Campos y comportamiento |
|---|---|
| texto | valor de 1 a 33 caracteres ASCII imprimibles |
| hora, fecha, periodo | Hora, fecha y AM o PM en modo de 12 horas |
| bateria, pasos, meta | Carga en porcentaje, pasos de hoy y meta diaria |
| temperatura, luna | Última temperatura guardada e iluminación lunar |
| rectangulo, progreso | ancho y alto en píxeles. Progreso representa la fracción de la meta diaria |
| imagen | ancho, alto y filas con puntos y #, igual que en los iconos |
| lcd | Hora de siete segmentos de 174 × 49 píxeles |
| contador | Aplicación de una página. Las flechas cambian el valor y OK lo guarda |
| minutos, dia | Minutos hasta medianoche o porcentaje transcurrido del día mediante Berry |
| estado | Indicadores de alarma, cronómetro, temporizador y señal horaria en una esfera. Reserva 144 × 38 píxeles |

El SDK deriva los permisos de las capas. Cada componente admite un programa Berry de la lista anterior, hasta 48 capas, 120.000 píxeles de dibujo acumulado y 8 KiB. V3 admite hasta tres aplicaciones y tres esferas. El paquete completo tiene un máximo de 65.535 bytes. El tamaño disponible en el reloj depende de los archivos instalados.

Si una capa sale de la pantalla, revisa la página y la posición indicadas en el error. Para calcular el ancho de la hora a escala 6, multiplica sus cinco caracteres por 6 píxeles y por 6 de escala. Ocupa 180 píxeles, así que x puede ir de 0 a 20.

Consulta el [formato binario](../Plugins/Formato.md) y la [API de los programas Berry residentes](API-alpha.1.md). Esta versión admite los programas Berry predefinidos. El editor visual está previsto para la beta.
