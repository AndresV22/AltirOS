# AltirOS 0.9.9 · Informe de revisión

[English](INFORME-REVISION-0.9.9.md) | **Español**

## Dictamen

Se mantiene la candidatura 0.9.9. No se confirmó ningún bloqueo en las pruebas locales. La publicación estable requiere validar el dispositivo físico. La revisión por componentes y las pruebas dirigidas no constituyen una certificación de seguridad ni una inspección visual de cada pantalla.

## Hallazgos y correcciones

| Prioridad | Evidencia antes del cambio | Corrección y verificación |
|---|---|---|
| Importante | AltirOS.ino leía el RTC directamente durante el portal y al calcular el siguiente despertar. Una lectura inválida podía llegar al cálculo del minuto. | sampleClock99 valida fechas de 2000 a 2099, hora y segundos antes de publicar la muestra. Reconstruye el día de semana. Se probaron límites, febrero y meses inválidos. |
| Importante | Online.cpp guardaba la nueva ciudad antes de eliminar weather92 y omitía el resultado del borrado. | La invalidación precede al cambio de perfil. Si falla, el perfil anterior permanece. Si falla la escritura posterior, puede perderse la caché y se requiere sincronizar. Se simularon ambos fallos y el guardado sin cambio de ubicación. Los errores de escritura del desfase se comunican. |
| Importante | Los valores de hambre y suciedad recuperados podían exceder los cinco estados gráficos de Mascota. | Se limita cada valor a 4 al cargar, sin cambiar el formato de almacenamiento. Se probaron los 256 valores de un byte. |
| Moderada | El SDK generaba identificadores repetidos con abcdefghijk-app. La sustitución global también podía alterar el identificador ritmo. | Se asignan los identificadores por campo y se distingue el de la aplicación. Se generaron y validaron ambos proyectos. |
| Moderada | Al finalizar un temporizador simulado se mantenía su hora de inicio y los indicadores podían seguir activos. Al restaurar podían quedar avisos pendientes. | El vencimiento detiene el contador. La restauración limpia avisos, marcas, ediciones y callbacks. Se probaron vencimiento, repetición y restauración. |
| Menor | Actividad mostraba coma decimal en inglés. | La distancia usa punto en inglés y coma en español en firmware y simulador. Falta inspección visual en pantalla física. |

## Cobertura y límites

- Firmware, navegación, alarmas, temporizador, sueño y actividad. Se revisaron rutas de inicio, persistencia, calendario, programación del despertar, alertas, refresco y presentación. Una prueba de plazos comprueba la prioridad de un aviso pospuesto sobre el temporizador.
- Portal y clima. Se revisaron las restricciones de origen, la separación de credenciales y los cambios de perfil. El portal local usa HTTP y la contraseña doméstica se conserva en preferencias sin cifrado adicional de AltirOS. La prueba no incluyó un teléfono real.
- Almacenamiento y plugins. Se probaron recuperación simulada, validadores, 18 paquetes incluidos los de prueba y copias alteradas. El CRC comprueba integridad. Los módulos oficiales tienen verificación adicional por SHA-256. No se autentica la autoría de cualquier paquete externo.
- SDK, Berry, Studio, simulador e idiomas. Se probaron los 1440 minutos de Berry, la exportación e importación bilingüe, textos de módulos y 22 lecturas de Tarot. Se comprobaron límites de textos declarativos. No se revisó línea por línea el código de terceros ni se midió el máximo de RAM en ejecución.

## Cómo reproducir

Desde la raíz ejecuta `python3 tests/run99.py` y `python3 tests/docs_parity.py`. Usa el [comando de compilación](Documentacion-tecnica.es.md) para Watchy v2.0 con Huge APP. Las pruebas locales no escriben en el reloj.

## Pendientes antes de 1.0.0

1. Comprobar idioma y selección de esfera después de reiniciar. Revisar Brisa y Ritmo, fechas, distancia y títulos largos en ambos idiomas.
2. Cambiar de ciudad desde el teléfono. Verificar que no reaparece el clima anterior y que la sincronización carga los datos nuevos.
3. Verificar los avisos durante el portal, suspensión, cambio de minuto y retorno tras dos minutos fuera del portal y del menú WiFi.
4. Comparar la descarga durante 24 horas en condiciones equivalentes y observar la RAM libre con WiFi y HTTPS.
5. Comprobar el modo seguro y la reactivación de plugins con copias de los archivos. Reservar las pruebas destructivas para un equipo respaldado.
