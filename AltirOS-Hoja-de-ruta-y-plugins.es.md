# AltirOS · Hoja de ruta y sistema de plugins

[English](AltirOS-Hoja-de-ruta-y-plugins.md) | **Español**

**Base 0.9.10-alpha.3 en pruebas · Meta 1.0.0**

Documento de planificación para Watchy v2.0 con ESP32-PICO-D4, pantalla de tinta electrónica de 200 × 200 y 4 MiB de flash. El gestor admite esferas, aplicaciones, paquetes con varios componentes y módulos oficiales. Las casillas permiten seguir el avance.

## Objetivo

Instalar y actualizar esferas, aplicaciones y recursos desde el celular, sin conectar el reloj por USB ni recompilar el firmware cada vez. El núcleo seguirá funcionando aunque se eliminen todos los plugins. Una función que necesite capacidades nuevas del núcleo podrá requerir actualizar AltirOS.

## Hoja de ruta

[Historial por versión](CHANGELOG.es.md). La 0.9.9 está implementada y pendiente de validación física. La nueva esfera original que reemplazará al diseño retirado queda sin versión asignada.

- [x] **0.8.1 · Estabilización.** Corregir errores, auditar la flash y medir la RAM libre durante el portal, las consultas HTTPS y el dibujo. Registrar autonomía de referencia.
- [x] **0.9.0 · Arquitectura modular.** Separar el núcleo de los módulos y habilitar el sistema de archivos. Verificar espacio útil y recuperación antes de decidir si se cambian las particiones.
- [x] **0.9.1 · Plugins declarativos.** Definir el paquete `.altiro`, el manifiesto, las instrucciones gráficas, los eventos y la primera esfera de prueba.
- [x] **Antes de la 0.9.2 o como parte de ella · Diseño de esferas.** Refinar la composición, la tipografía, los márgenes y el contraste para que cada esfera tenga identidad propia y la hora se lea de un vistazo en tinta electrónica de 200 × 200 a 1 bit.
  - [x] Rediseñar Analógica, Compañero, Cuenta regresiva, Principal, Clásica, Resumen, Lunar y Actividad.
  - [x] Dar un retoque sutil a Minimal. Conservar su sencillez y afinar proporciones, alineación y espacios.
  - Mantener sin cambios Pixel, Cumbre, Terminal y Tarot.
- [ ] **0.9.2 · Gestor web, clima y cronómetro.** Instalar, configurar, actualizar, activar, desactivar y desinstalar paquetes desde el celular.
  - [ ] **Clima.** Mostrar en la pantalla principal la máxima y la mínima previstas para hoy en °C junto a la temperatura actual. Conservar el pronóstico de los tres días siguientes.
  - [ ] **Cronómetro.** Mostrar el tiempo en formato `HH:MM:SS:XX`, con dos cifras para las centésimas de segundo (00 a 99), al consultar, pausar o marcar una vuelta. Refrescar la pantalla solo al pulsar un botón. Verificar en el reloj la precisión real de la medición, incluso tras el sueño profundo.
- [ ] **0.9.3 · Esferas.** Registro dinámico y selector unificado con vista previa. Migración gradual a archivos independientes, con Minimal integrada como respaldo. Verificar consumo y legibilidad en el reloj.
- [ ] **0.9.4 · Aplicaciones.** Aplicaciones externas, menús dinámicos y ajustes por plugin implementados. Incluye paquetes con aplicación y esferas, catálogo dinámico, alertas de espacio y preinstalación de Cumbre activa junto a Mascota, Astro, 18 SEP y Tarot desactivados. Validar Contador y Panel en el reloj y probar la activación, desactivación y eliminación desde Ajustes → Plugins.
- [ ] **0.9.5 · Seguridad y recuperación.** Implementados modo seguro, índice redundante, comprobación de paquetes, restauración y limpieza. Pruebas locales completadas. Validar en el reloj los arranques, cortes de energía, tiempos, memoria dinámica y autonomía antes de cerrar.
- [x] **0.9.6 · Scripts.** Berry seleccionado por memoria y latencia. Pruebas aisladas superadas en Watchy. Integración inicial limitada a una expresión aprobada. El usuario confirmó el funcionamiento en hardware. La medición eléctrica se pospone.
- [ ] **0.9.7 · Componentes compartidos.** Implementados manifiesto, recursos y widgets compartidos para una app y una esfera por paquete. Falta validar Horizonte en hardware.
- [x] **0.9.8 · SDK, documentación y editor visual de esferas.** Publicar la especificación del formato, la API, ejemplos, herramientas de validación y una guía para desarrolladores.
  - [ ] Añadir comentarios breves y precisos para facilitar la lectura del código a desarrolladores y asistentes de IA.
    - Al inicio de cada archivo, resumir en una o dos líneas su objetivo y su responsabilidad dentro de AltirOS.
    - Antes de cada función o método, indicar qué hace y qué significan sus parámetros. Aclarar unidades, valor de retorno y efectos secundarios cuando sean relevantes. Evitar repetir lo evidente.
  - [x] Integrar en el simulador un editor web para crear esferas sin programar, con un lienzo de 200 × 200 píxeles y vista previa en tiempo real a 1 bit.
  - [x] Permitir arrastrar y ordenar por capas la hora, textos, imágenes, figuras e indicadores de batería, pasos, clima y astronomía. Ofrecer selección de tipografías y tamaños.
  - [x] **Alpha 1 · Estados para widgets.** La esfera experimental Estado consulta si hay al menos una alarma habilitada, si el cronómetro está en marcha, si el temporizador está en marcha y si la señal horaria está habilitada.
  - [x] **Alpha 1 · API de programas residentes.** Dibujo, texto normal y negrita, páginas y botones de Pulso, vibración limitada y recuperación tras errores de ejecución. Los cuatro indicadores de Estado se validaron en el Watchy. Pulso también se validó en el Watchy.
  - [x] **Alpha 2 · Señal horaria.** Ajustes → Señal horaria guarda el modo y el intervalo, incluidos tramos nocturnos. Apagada por defecto, con horario inicial de 08 a 21.
  - [x] **Alpha 2 · Catálogo y V3 experimental.** Activación múltiple, selección independiente, iconos, permisos y contador por paquete. Dúo disponible para pruebas físicas.
  - [x] **Alpha 3 · SDK.** Generador de proyectos JSON, compilación V3, validación e inspección de paquetes, guía y ejemplo Brisa con Ritmo, comprobados en Watchy.

  - [x] **Beta 1 · Indicadores en el editor visual.** Añadir cuatro widgets opcionales para mostrar esos estados en las esferas de AltirOS Studio y permitir simularlos en la vista previa.
  - [x] Convertir imágenes a 1 bit y mostrar el tamaño estimado del paquete.
  - [x] Importar y editar esferas V1 o extraídas de V3, validar y exportar esferas independientes V1.
  - [x] **Beta 1.1 · Studio.** Guías, formatos de fecha y hora, fase lunar, círculos, iconos, barras y capas de estado combinables. Dial analógico configurable y ejemplos Selene y Órbita disponibles para probar en el reloj.
  - [x] **Beta 2 · Migración.** Cumbre en V3 declarativo. Mascota, Astro, 18 SEP y Tarot en V3 oficial con verificación SHA-256. Migración transaccional sin alterar estados, preferencias ni recursos. Pruebas locales de falta de espacio, fallo de escritura y conservación de Cumbre personalizada. Prueba física pendiente.
  - [x] **Beta 3 · Instalación y compatibilidad.** Validación previa en el teléfono, controles de escritura y de componentes, CRC optimizado, comentarios y pruebas de regresión locales. Pendiente de prueba física.
- [ ] **0.9.9 · Candidato estable.** Medir estabilidad, autonomía, suspensión, compatibilidad y recuperación en el reloj físico.
  - [x] Inglés predeterminado y español en Ajustes → Idioma. Preferencias independientes en reloj y HTML. El panel móvil sigue el idioma del reloj.
  - [x] Días, meses y fechas localizados. Catálogos reutilizables, textos bilingües en Studio y SDK, Brisa 1.1.0.
  - [x] Trasladar los cinco paquetes experimentales a pruebas internas y actualizar descargas y documentación.
  - [ ] Probar en Watchy el cambio de idioma tras reiniciar, el panel móvil y las dos vistas de Brisa.
- [x] **0.9.10-alpha.1** Scripts Berry restringidos, API de aplicaciones, SDK y Vasos. Vasos funcionó en el Watchy físico.
- [x] **0.9.10-alpha.2** Editor visual de aplicaciones y simulador interactivo.
- [x] **0.9.10-alpha.3** Estado compartido entre aplicación y esferas, contador persistente, meta y reinicio diario, editor integrado en Studio, texto dinámico, barras e imágenes condicionales. Vasos 1.1.0 incluye hidratacion.
  - [ ] Probar actualizaciones, cambio de día y ajustes en el Watchy. Ampliar los campos fijos a variables con nombres definidos por el usuario y ajustes configurables en el reloj y el panel del teléfono.
- [ ] **0.9.10-beta.1** Rendimiento, controles de seguridad, ejemplos y documentación de desarrollo.
- [ ] **1.0.0 · Primera versión estable.** Cerrar la API compatible, distribuir el núcleo, los plugins validados, el manual y las instrucciones de actualización y recuperación.

### Después de la 1.0.0 · Sin versión asignada

- [ ] Integrar Bluetooth y las notificaciones del teléfono en AltirOS. Medir el impacto en la autonomía y comprobar la convivencia con WiFi.
- [ ] Planificar una app complementaria para Android e iOS con Flutter como tecnología propuesta. Evaluar en cada plataforma los permisos y las opciones de conexión y entrega de notificaciones.

## Presupuesto de memoria

La compilación 0.8.0 completa usa el esquema Huge APP sin OTA de Espressif 4.0.0. Las cifras provienen de la compilación local y de la tabla de particiones `huge_app.csv`.

| Recurso | Capacidad o consumo |
|---|---:|
| Flash física | 4 MiB |
| Partición de aplicación | 3.145.728 bytes |
| Firmware de referencia 0.8.0 | 1.450.218 bytes · 46 % |
| Margen en la partición de aplicación | 1.695.510 bytes · 1,62 MiB |
| Partición de archivos SPIFFS | 917.504 bytes · 896 KiB |
| Presupuesto orientativo para SPIFFS | 672 KiB antes de descontar otros archivos y reservas |
| RAM global estática | 58.096 de 327.680 bytes · 17 % según el compilador |

El espacio libre de la partición de aplicación no se suma automáticamente al almacenamiento de plugins. [Espressif estima que SPIFFS puede aprovechar de manera fiable alrededor del 75 % de su partición](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/storage/spiffs.html). Antes de asignar cuotas hay que medir la ocupación real y reservar espacio para actualizaciones y recuperación. La RAM estática tampoco refleja el pico de consumo de WiFi, TLS, JSON, imágenes o un intérprete.

La modularidad permite elegir qué instalar. El motor de plugins y los paquetes instalados también consumen flash. Conviene medir el ahorro real antes de modificar la tabla de particiones y preparar una migración que proteja ajustes y mascotas.

## Arquitectura propuesta

### Núcleo permanente

- Pantalla, motor gráfico, refresco, botones y vibración.
- Reloj, fecha, batería, acelerómetro, energía y suspensión profunda.
- Configuración, WiFi, servidor web y, cuando esté disponible, Bluetooth.
- Sistema de archivos, gestor de plugins, permisos, API y recuperación.
- Esfera predeterminada y acceso a Ajustes incluso si falla un paquete.

### Cinco familias de plugins

| Familia | Ejemplos |
|---|---|
| Esferas | Terminal, analógica, Cumbre, Tarot |
| Aplicaciones | Calendario, mascota virtual, astronomía |
| Widgets | Batería, pasos, temperatura, fase lunar |
| Paquetes gráficos | Iconos, fuentes, ilustraciones, razas de mascotas |
| Servicios | Proveedores de clima, sincronización, notificaciones |

Una aplicación podrá incluir su propia esfera. Separar ilustraciones y lógica permitirá cambiar la baraja del Tarot o añadir mascotas sin reemplazar el motor correspondiente.

### Elección del motor

| Opción | Ventajas | Límites y decisión |
|---|---|---|
| Declarativa | Poco uso de RAM, instrucciones acotadas, distribución sencilla | Primera etapa. El núcleo debe conocer cada operación |
| Scripts con Lua o Berry | Reglas, condiciones y estados propios | Segunda etapa si las pruebas permiten limitar CPU, RAM y permisos |
| Módulos nativos compilados | Máxima flexibilidad y rendimiento potencial | Aplazados por compatibilidad binaria, acceso al hardware y recuperación |

El enfoque recomendado es híbrido. Empezar con un formato declarativo para texto, hora, fecha, imágenes, formas y datos compartidos. Evaluar scripts después, por ejemplo para reglas de evolución de una mascota.

### Estimaciones iniciales por paquete

Son aproximaciones en KB, no límites ni mediciones de paquetes terminados. Dependen de la compresión, los recursos y las funciones que comparta el núcleo.

| Paquete | KB estimados |
|---|---:|
| Terminal | 2–5 |
| Analógica | 3–8 |
| Cumbre | 1,94 |
| Tarot | 65–85 |
| Mascota virtual | 15–35 |
| Astronomía | 15–30 |
| Clima | 5–15 |
| Calendario | 3–8 |
| Actividad física | 5–15 |
| 18 SEP | 2–5 |
| Colección de iconos | 5–20 |

Como referencia real, los 22 mapas de bits actuales de Tarot ocupan 63.536 bytes a 152 × 152 píxeles y un bit por píxel, sin contar textos ni código.

## Instalación desde el teléfono

1. Descargar el archivo `.altiro` en el teléfono antes de conectarse a la red temporal del reloj.
2. Abrir **Ajustes → WiFi → Configurar**, pulsar Arriba y escanear el QR. También se podrá usar la clave temporal.
3. Abrir **http://192.168.4.1/** y entrar en **Gestionar plugins de esfera**.
4. Seleccionar el archivo y pulsar **Revisar paquete**. Revisar versión, tamaño, permisos, compatibilidad y espacio restante.
5. Validar el paquete antes de activarlo. Si una actualización falla, conservar la última versión funcional.
6. Activar o invertir el tono y cerrar la red para volver al modo de bajo consumo.

El gestor mostrará almacenamiento ocupado y disponible, nombre, versión, tamaño y estado de cada plugin. Permitirá actualizar, configurar, activar, desactivar, desinstalar, reordenar, exportar la configuración y restaurar valores iniciales. Desactivar conserva el archivo. Desinstalar libera espacio y debe aclarar qué sucede con los datos guardados.

## Formato conceptual .altiro

Ejemplo para una futura versión con soporte de scripts. En la primera etapa se usaría una descripción declarativa en lugar de `main.script`. El contenedor, el esquema definitivo y el mecanismo de firma quedan por definir.

```text
Tarot.altiro
├── manifest.json
├── icon.bmp
├── settings.json
├── main.script
├── assets/
│   ├── el_loco.bmp
│   ├── el_mago.bmp
│   └── la_papisa.bmp
└── textos/
    └── significados.json
```

Ejemplo de manifiesto

```json
{
  "name": "Tarot",
  "id": "tarot",
  "version": "1.0.0",
  "author": "Relojes Altiro",
  "minimumOS": "1.0.0",
  "type": ["application", "watchface"],
  "permissions": ["clock", "storage"],
  "refresh": "minute"
}
```

Validar el identificador, la versión del sistema, las rutas internas, los tamaños, los recursos, los permisos solicitados y la integridad antes de instalar. Para distribuir paquetes de terceros, definir cómo autenticar su origen y revocar versiones defectuosas. Mantener los datos de cada plugin separados de las credenciales y preferencias del reloj.

## API propuesta para desarrolladores

| Funciones conceptuales | Responsabilidad |
|---|---|
| `clock.time()`, `clock.date()` | Hora y fecha locales |
| `battery.level()`, `activity.steps()` | Batería y pasos |
| `weather.current()`, `moon.phase()` | Último clima guardado y fase lunar |
| `screen.text()`, `screen.image()`, `screen.circle()` | Texto, mapas de bits y figuras |
| `motor.vibrate()` | Solicitar vibración dentro de la política del sistema |
| `storage.save()`, `storage.load()` | Preferencias y datos privados del plugin |
| `buttons.onPress()` | Recibir pulsaciones autorizadas |

Los plugins reutilizarán servicios del núcleo. Por ejemplo, una esfera que muestre temperatura debe leer la caché compartida sin abrir una conexión WiFi cada minuto.

## Eventos y autonomía

| Evento | Cuándo se ejecuta |
|---|---|
| `onOpen` | Al abrir la aplicación |
| `onClose` | Al salir |
| `onButton` | Al pulsar un botón |
| `onMinute` | Al cambiar el minuto con la esfera visible |
| `onDay` | Al procesar el cambio de fecha en un despertar oportuno |
| `onSync` | Durante una sincronización autorizada |
| `onAlarm` | Al vencer una alarma |

El núcleo decidirá cuándo despertar y refrescar la tinta electrónica. Un plugin inactivo no debe mantener despierto el ESP32. Limitar tiempo de ejecución, RAM, almacenamiento, red, vibraciones y frecuencia de refresco. Mantener el regreso al reloj tras dos minutos de inactividad, con la excepción explícita del portal WiFi. Conservar avisos puntuales como el refresco al terminar Timer.

## Catálogo y herramientas futuras

Un repositorio gratuito en GitHub podría organizar las descargas sin mantener un servidor propio.

```text
AltirOS-Plugins/
├── watchfaces/
├── applications/
├── widgets/
├── themes/
├── services/
└── catalog.json
```

Primero se descargarían los paquetes al teléfono. Más adelante, el panel podría mostrar un catálogo con vistas previas y compatibilidad. Habrá que resolver el acceso a internet cuando el celular esté conectado a la red temporal del reloj.


## Primera prueba recomendada

Tras la auditoría, instalar una esfera declarativa sencilla desde el celular. Comprobar que puede mostrar hora, fecha y batería, conservar sus ajustes al reiniciar, respetar la suspensión y desinstalarse sin afectar al reloj. Repetir con un paquete corrupto y una actualización interrumpida. Comparar el consumo con la 0.8.0 antes de migrar las aplicaciones restantes.

## Primera prueba de compatibilidad

Consulta los límites actuales en la [guía técnica](Documentacion-tecnica.es.md).

1. Sigue la [configuración desde el teléfono](Manual.es.md#primera-conexión-desde-el-celular) e instala [Brisa](SDK/brisa.altiro).
2. Mantén Cumbre activa. Comprueba que ambas esferas aparecen y que Ritmo se abre desde el menú de aplicaciones.
3. Cambia de idioma y comprueba fechas y rótulos bilingües. Reinicia y verifica que se conserve la selección.
4. Desactiva Brisa, comprueba que desaparezcan sus componentes y actívala de nuevo. Prueba la recuperación por separado con copias guardadas de tus paquetes.
