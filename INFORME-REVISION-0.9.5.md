# Revisión de AltirOS 0.9.5

Se revisaron los cambios locales sobre la 0.9.4 en almacenamiento, recuperación, persistencia de ajustes y gestión web de plugins. Los seis hallazgos de este informe tienen corrección y pruebas locales. Queda pendiente la validación en el reloj.

## Bloqueante

**B1 · Riesgo de eliminar paquetes válidos.** Al quitar la clave de publicación `catalog94` con cinco paquetes instalados, el gestor devolvió un catálogo sano con cero elementos y cinco candidatos a limpieza. También se podía aceptar una cabecera vacía sin comprobar su banco.

[Índice](AltirOS/src/Index94.h) y [recuperación](AltirOS/src/Recovery95.h) ahora comprueban si existen bancos antes de volver al formato antiguo o iniciar un catálogo. Se comprueba el banco de los índices vacíos. Si falta información necesaria se bloquean la instalación automática y la limpieza. Se conservan los archivos para diagnóstico.

## Importantes

**I1 · Operaciones sobre una posición reutilizada.** Una pestaña antigua podía borrar el paquete que sustituyó al seleccionado. El [panel](AltirOS/src/Portal092.h) incluye posición, identificador y versión. El [gestor](AltirOS/src/Storage09.cpp) verifica los tres campos antes de actuar. Las pestañas anteriores a esta corrección deben recargarse. Reinstalar exactamente el mismo identificador y versión en la misma posición se considera el mismo paquete.

**I2 · Confirmación prematura de ajustes.** [Ajustes iniciales](AltirOS/src/Rescue95.h) espera a que se desactive la esfera externa antes de modificar las preferencias. El [firmware](AltirOS/AltirOS.ino) acumula errores y guarda antes de mostrar el resultado. Las escrituras de varias claves siguen siendo independientes. Si aparece «No completado», comprueba los ajustes al reiniciar.

**I3 · Limpieza con un listado incompleto.** [Recuperación](AltirOS/src/Recovery95.h) identifica candidatos en un mapa de 448 bytes y cierra el directorio antes de eliminar archivos. Un error de lectura o cierre cancela el borrado. Si falla una eliminación posterior, se informa del fallo y los archivos ya eliminados permanecen eliminados.

## Sugerencias aplicadas

- **S1.** [Recuperación](AltirOS/src/RescueView95.h) muestra «Sin copia del índice» cuando falla la réplica. El siguiente arranque vuelve a intentarlo.
- **S2.** El [banco de pruebas](tests/storage95.cpp) cubre la pérdida de metadatos, el índice vacío incoherente, una réplica no escribible, comandos web desactualizados y errores al enumerar archivos.

## Verificación

Ejecuta `python3 tests/storage95.py` desde la raíz. Usa archivos temporales y sustitutos de SPIFFS y NVS. La prueba pasó. También pasaron las pruebas auxiliares locales del panel web, simulador, navegación de recuperación, fallo al desactivar la esfera, migración, paquetes de fábrica y catálogo de 275 paquetes.

Arduino CLI compiló para Watchy v2.0 con Huge APP. El programa ocupa 1.505.414 bytes y las variables globales 58.104 bytes. Persiste la advertencia de arquitectura AVR de Rtc_Pcf8563.

En hardware queda comprobar el portal con dos pestañas, la persistencia tras reiniciar y la recuperación con el almacenamiento real. No se cargó firmware ni se borraron datos del reloj.
