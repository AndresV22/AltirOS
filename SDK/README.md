# Crear plugins para AltirOS · 0.9.10-alpha.2

[Berry app API](API10.md) · [API de aplicaciones Berry](API10.es.md)

## Texto en dos idiomas

[Brisa 1.1.0](brisa.json) incluye ejemplos en una esfera y en una aplicación. En una capa de texto usa un valor fijo o un objeto con las claves `en` y `es`.

```json
{"tipo":"texto","x":10,"y":145,"valor":{"en":"STEPS","es":"PASOS"},"escala":1}
```

Cada versión admite entre 1 y 33 caracteres ASCII imprimibles. La más larga determina el tamaño. El SDK asigna la versión mínima 0.9.9 al componente y al paquete que lo contiene. Las capas con un único texto conservan la codificación anterior.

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
5. Sigue las [instrucciones de instalación desde el teléfono](../Manual.es.md#gestionar-plugins-desde-el-reloj). Para actualizar un paquete instalado aumenta la versión, por ejemplo de `[1,0,0]` a `[1,0,1]`. Conserva el identificador y el orden de los componentes de cada tipo.

## Editar el diseño

Abre [brisa.json](brisa.json) como referencia. Prueba a cambiar PASOS por HOY y a bajar la escala de la hora de 6 a 5. Las coordenadas cuentan píxeles desde la esquina superior izquierda, con x hacia la derecha e y hacia abajo. Las capas se dibujan en orden. Usa `"inverso":true` para dibujar en el color del fondo sobre un rectángulo relleno.

Cada proyecto contiene `id`, `version` (tres enteros de 0 a 255, al menos uno positivo) y `componentes`. El campo opcional `contador` establece el valor inicial de 0 a 63. Los identificadores empiezan por una letra minúscula y admiten hasta 15 letras ASCII minúsculas, números o guiones.

- Una **esfera** usa `"tipo":"esfera"` y una lista `capas` que debe incluir hora o lcd. El reloj la actualiza al cambiar de minuto.
- Una **aplicación** usa `"tipo":"app"` y `paginas`, una lista de una a cuatro listas de capas. El campo opcional `icono` recibe 32 cadenas de 32 caracteres. Cada # enciende un píxel y cada punto lo deja libre.
- Cada capa lleva `tipo`, `x` e `y`. Los textos y datos usan `escala` de 1 a 12, con 2 como valor inicial. Cada carácter reserva 6 × 8 píxeles multiplicados por la escala.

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
| minutos, dia | Minutos hasta medianoche o porcentaje transcurrido del día |
| alarma, cronometro, temporizador, senal | Indicadores independientes de esfera desde beta 1. Escala de 1 a 12, con 8 × 8 píxeles de base |
| estado | Indicadores de alarma, cronómetro, temporizador y señal horaria en una esfera. Reserva 144 × 38 píxeles |

El SDK deriva los permisos de las capas. Cada componente admite hasta 96 capas, 240.000 píxeles de dibujo acumulado y 8 KiB. V3 admite hasta tres aplicaciones y tres esferas. El paquete completo tiene un máximo de 65.535 bytes. El tamaño disponible en el reloj depende de los archivos instalados.

Si una capa sale de la pantalla, revisa la página y la posición indicadas en el error. Para calcular el ancho de la hora a escala 6, multiplica sus cinco caracteres por 6 píxeles y por 6 de escala. Ocupa 180 píxeles, así que x puede ir de 0 a 20.

Consulta el [formato binario](../Plugins/Formato.md) y la [API de los programas Berry residentes](API-alpha.1.md). La alfa admite también aplicaciones con scripts Berry restringidos. El [editor visual](../Manual.es.md#altiros-studio) está integrado en el simulador.

## Paquetes oficiales desde beta 2

Cumbre se distribuye en V3 declarativo con su componente de esfera original. Los módulos oficiales Mascota, Astro, 18 SEP y Tarot se distribuyen en V3 de tipo 3. Sus imágenes RV32 están verificadas con SHA-256 y tienen herramientas de desarrollo propias en Plugins/modulos. El SDK permite inspeccionarlas y validarlas con las mismas huellas del reloj. Los cuatro módulos conservan su interfaz y recursos históricos. Studio puede extraer y editar Cumbre desde su contenedor V3.

## Opciones de esfera desde beta 1.1

Estas opciones se aplican dentro de `capas`. Cada esfera requiere una capa de hora digital o analógica. AM/PM por sí solo es un indicador.

| tipo | Parámetros adicionales |
|---|---|
| hora | `formato` opcional entre `24h`, `12h`, `12h AM/PM`, `lcd24`, `lcd12` y `AM/PM`. LCD ocupa 174 × 49 y usa tamaño fijo. |
| fecha | `formato` opcional entre DD/MM/AAAA, MM/DD/AAAA, DD/MM, MM/DD, AAAA-MM-DD, DDD, DD, MMM, AAAA, DD MMM, DD/MM/AA, MM/DD/AA y MM |
| analogico | `diametro` de 32 a 200, `marcas` de 0, 4, 12 o 60, `manecillas` finas, clasicas o contrapeso y `borde` booleano |
| circulo | `diametro` de 1 a 200 y `relleno` opcional, true o false |
| fase_lunar | `hemisferio` sur o norte y `escala` de 1 a 12 |
| progreso | `ancho`, `alto` y `fuente` entre pasos, bateria, dia, semana, mes, anio, luna y hora |
| icono | `simbolo` entre bateria, actividad, arbol, corazon, calendario, gota, sol, nube, wifi, rayo, diana, ubicacion, paraguas y flecha. Escala de 1 a 12. |

Se pueden combinar minutos, dia y estado en una sola esfera. Los formatos anteriores de hora y fecha siguen el ajuste del reloj y el diseño abreviado original, respectivamente.

Para crear una esfera analógica, guarda este contenido como `agujas.json` y ejecuta `python3 SDK/altiro.py compilar agujas.json` desde la raíz del proyecto.

```json
{
  "id": "agujas",
  "version": [1, 0, 0],
  "componentes": [{
    "tipo": "esfera",
    "id": "agujas",
    "capas": [
      {"tipo": "fecha", "formato": "DD", "x": 132, "y": 92},
      {"tipo": "analogico", "x": 4, "y": 4, "diametro": 192, "marcas": 60, "manecillas": "clasicas", "borde": true}
    ]
  }]
}
```


### Plugins de un solo idioma

Una cadena literal se muestra igual en ambos idiomas. El SDK también acepta un objeto con una sola clave, por ejemplo `{"es":"PASOS"}` o `{"en":"STEPS"}`, y lo convierte en texto fijo. Si incluyes ambas claves, el reloj elige según su idioma. Los datos automáticos, como el día de la semana, siguen la configuración del reloj.
