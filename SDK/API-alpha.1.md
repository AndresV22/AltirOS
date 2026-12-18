# API de Berry en la 0.9.8-alpha.1

Estado es una esfera opcional que ejecuta un programa revisado incluido en el firmware. Usa los mismos eventos de dibujo y límites de memoria e instrucciones que el motor anterior. El formato V3 y la instalación de código personalizado quedan para etapas posteriores.

| Función | Resultado |
|---|---|
| `alarm_enabled()` | Alguna alarma programada está habilitada |
| `chrono_running()` | El cronómetro está en marcha |
| `timer_running()` | El temporizador está en marcha |
| `chime_enabled()` | La señal horaria está habilitada |
| `clock_hour()`, `clock_minute()` | Hora civil de 0 a 23 y minuto de 0 a 59 |
| `clock_day()`, `clock_month()` | Día y mes civil desde 1 |
| `battery_percent()` | Batería en porcentaje |
| `activity_steps()`, `activity_goal()` | Pasos y meta diaria |
| `weather_temperature()` | Grados Celsius enteros de la caché o nil |
| `astro_moon()` | Porcentaje iluminado de la Luna |
| `event_kind()` | Apertura 1, minuto 2, botón 4 y vista previa 8 |
| `display_row(indice, texto)` | Prepara una fila 0 o 1 de hasta 12 caracteres ASCII |

Las funciones `display_pixel(x, y)`, `display_fill_rect(x, y, ancho, alto)` y `display_text(x, y, escala, texto)` preparan hasta ocho operaciones adicionales dentro del lienzo de 200 × 200. El texto admite ASCII y escalas de 1 a 6. Estado limita el texto a sus dos filas. Pulso usa el lienzo completo.

El motor entrega el resultado solo cuando el programa termina correctamente. La esfera muestra A, C, T o S para cada estado activo y un guion para los demás. La señal indica que está habilitada aunque la hora actual quede fuera de su franja.

Estado usa la operación 17 del formato 1. Esta invoca el ejemplo residente y requiere mínimo 0.9.8 y los cuatro permisos de lectura. El simulador representa los mismos estados con JavaScript.

## Pulso y los eventos de aplicación

La operación 18 activa el programa residente Pulso en una app de dos páginas. El sistema controla el cambio de página y reserva Atrás, las pulsaciones largas y las combinaciones. El programa recibe los datos de la página nueva.

| Función | Resultado o acción |
|---|---|
| `event_page()` | Página desde 0 |
| `event_key()` | 0 al abrir, 1 arriba, 2 abajo y 3 OK |
| `system_language()` | Código inicial es |
| `display_line(x, y, x2, y2)` | Línea entre los extremos |
| `display_rect(x, y, ancho, alto)` | Rectángulo de contorno |
| `display_circle(x, y, radio)` y `display_disc(x, y, radio)` | Círculo de contorno o relleno |
| `display_progress(x, y, ancho, alto, porcentaje)` | Área rellena del 0 al 100 % |
| `display_icon(x, y)` | Icono residente de 8 × 8 |
| `display_font(estilo)` | 0 para normal y 1 para negrita con la fuente incorporada |
| `display_width(texto, escala)` | Ancho en píxeles |
| `vibration_pulse(ms)` | Solicitud de hasta 100 ms con OK, una por dibujo y como máximo una por segundo |

La cuota es de ocho órdenes gráficas y dos filas por dibujo. La prueba de fallo de tests/berry96.py introduce un círculo fuera del lienzo después de preparar un píxel y comprueba que se descarta el resultado y que la siguiente ejecución funciona.

Ante tres errores seguidos del mismo plugin durante el dibujo principal, AltirOS intenta desactivarlo. Si falla la escritura del catálogo entra en modo seguro. La vista previa queda fuera de ese contador. El límite de instrucciones de Berry se aplica al intérprete. La carga de programas desde paquetes corresponde a la siguiente etapa.
