# Experimento 0.9.6

Banco independiente del firmware. Lua 5.4.8 y Berry 9f6fbc97da31881e12391b1c2812bd0b33500c12, con enteros y flotantes de 32 bits. Para preparar las fuentes, extrae Lua en lua-5.4.8 y clona Berry en berry dentro de un directorio de trabajo vacío. Ejecuta `python3 preparar.py /ruta/al/directorio` y compila Motores para Watchy v2.0 Huge APP con esp32 4.0.0. El directorio Motores se regenera. El programa espera la letra T por serie a 115200.

Se alternan los motores cada ronda y se descartan las dos primeras. Se mide creación, compilación, cálculo y cierre en conjunto. Se informa mediana y p95 de latencia y máximo consumo incremental del heap interno del sistema. La pila y la RAM estática no están incluidas en el pico. La suma de las diferencias de memoria libre permite investigar fugas. Ambos cálculos deben dar 3410.

medir.py es específico del Mac y puerto de pruebas. Requiere pyserial, esptool y los binarios en finalbin. Lee la tabla de particiones y respalda solo los sectores de aplicación que va a sustituir a 115200 baudios, en bloques de hasta 64 KiB con dos reintentos por bloque. No genera una copia completa de la flash. Verifica el área que sobrescribirá y restaura los sectores de aplicación al terminar. Si se interrumpe, repetir desde la misma carpeta con el mismo dispositivo. Nunca publicar flash.bin ni original.bin.

Antes de elegir motor, comparar también energía por ciclo de un minuto con instrumental externo, alimentación de batería, misma pantalla y sueño profundo, frente al firmware de referencia. Este microbenchmark por USB solo mide tiempo y memoria. Falta probar límites de ejecución y aislamiento antes de admitir scripts externos.

## Prueba física del 17 de diciembre de 2026

[Registro del ESP32-PICO-D4 a 240 MHz](watchy-240MHz.csv). Los 40 resultados por motor tras el calentamiento coincidieron con el cálculo de referencia. La verificación del firmware restaurado fue satisfactoria.

| Motor | Mediana (µs) | p95 (µs) | Pico adicional de heap (B) | Saldo acumulado (B) |
|---|---:|---:|---:|---:|
| Lua | 2732,5 | 2893 | 5256 | 0 |
| Berry | 2040,5 | 2217 | 2468 | 0 |

Berry es el candidato preliminar. La prueba excluye los dos primeros ciclos y no mide corriente ni energía por minuto. Un saldo cero en esta tanda no descarta fugas en otras cargas.

## Seguridad de Berry, antes de integrar

Ejecuta `python3 banco.py /ruta/al/directorio` con la misma revisión en el subdirectorio berry. Compila y ejecuta los 13 casos nativos antes de preparar Seguridad para Arduino. Compila para Watchy v2.0 Huge APP en secbin. El lanzador Seguridad-Berry.command llama a medir.py con --seguridad y usa el mismo mecanismo de restauración. Si falla, mantén el mismo reloj conectado y conserva restaurar.txt y el respaldo.

La cuota de 32 KiB cuenta las solicitudes gestionadas por Berry y nuestras cabeceras, sin la pila nativa ni el gasto interno del asignador del sistema. La VM comprueba el presupuesto cada 1024 instrucciones y sale al alcanzar 16 controles. Esto no impone un plazo de tiempo absoluto a las funciones nativas ni al compilador. La prueba solo procesa fuentes fijas. Un resultado correcto no autoriza la ejecución de scripts arbitrarios.

Los campos SEC96 son nombre, éxito, código de Berry, controles de instrucciones, pico de bytes, bytes pendientes tras destruir la VM y solicitudes rechazadas por la cuota. El último caso verifica un cálculo en una nueva VM tras agotar la anterior.
