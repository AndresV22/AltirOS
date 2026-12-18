# Historial de AltirOS

[English](CHANGELOG.md) | **Español**

Cada sección describe las funciones y los límites de esa versión. Para instalar la versión actual, consulta la [guía de instalación](README.es.md#instalación-en-el-reloj). Las funciones previstas figuran en la [hoja de ruta](AltirOS-Hoja-de-ruta-y-plugins.es.md).

## 0.9.10-alpha.3 · Vasos 1.1.0

- Aplicaciones y esferas comparten contador, meta diaria y preferencia de reinicio. Studio permite crear esferas vinculadas, texto dinámico, imágenes condicionales y barras de progreso.
- Actualiza el firmware con Huge APP y el borrado completo desactivado. Instala Vasos sobre la versión anterior para conservar el contador y añadir hidratacion.
- Las pruebas locales cubren la máquina virtual, el SDK, el simulador, la actualización del paquete y el cambio de día. Falta validar en el reloj físico.

## 0.9.10-alpha.2 · AltirOS Studio

- Crea aplicaciones Berry, arrastra elementos, edita código y simula los botones. Importa o exporta una aplicación con hasta 3 esferas. El simulador interpreta el subconjunto compatible en JavaScript.
- Las fuentes modulares del simulador generan un único HTML sin conexión. Abre el archivo actualizado para usar el editor. Los paquetes utilizan el motor de la 0.9.10-alpha.1. Conserva Huge APP y desactiva el borrado completo al actualizar el reloj.
- Vasos se probó en el reloj físico con alpha.1. Las pruebas locales de alpha.2 cubren la compilación, los botones, la exportación del SDK y la validación de paquetes. Falta la prueba física del paquete combinado.

## 0.9.10-alpha.1 · Berry

- El SDK empaqueta un script Berry restringido con permisos declarados para los datos. El reloj valida el script antes de ejecutarlo y solo dibuja el resultado si termina correctamente.
- Vasos demuestra botones, idioma, batería y estado guardado. Los paquetes existentes siguen siendo compatibles. Conserva Huge APP y desactiva el borrado completo de la flash al actualizar.
- Pruebas locales de máquina virtual y almacenamiento. Falta probar en el Watchy físico. Los scripts propios requieren el reloj hasta que el simulador los admita.

## 0.9.9 · Inglés y español

- El widget de pasos reserva cinco cifras y muestra como máximo 99999. Studio usa ese valor como ejemplo. El recuento real no cambia.
- Studio muestra la batería al 100% en la vista previa para que puedas colocar el valor completo.
- Ajustes → Energía permite reiniciar o apagar con confirmación. Mantén Atrás + Arriba + Abajo durante 3 segundos para abrir el menú. OK despierta el reloj del reposo profundo. Las alarmas quedan suspendidas durante el apagado.
- El reloj guarda y verifica el idioma antes de refrescar la pantalla. La prueba de botones quita el relleno al soltar cada botón.
- Studio, el simulador y el reloj alinean a la derecha los valores variables y las etiquetas bilingües. El SDK admite etiquetas en un solo idioma. Los paquetes instalados siguen siendo compatibles.
- Para actualizar, conserva Huge APP y deja desactivado el borrado completo de la flash. Se verificaron la compilación y las pruebas locales. Falta comprobar estos cambios en el reloj físico.

- El inglés es el idioma inicial del reloj y del HTML. Ajustes → Idioma cambia el reloj y su panel WiFi. El simulador y Studio comparten una preferencia local independiente.
- Se adaptan días, meses y fechas automáticas. Se conservan los formatos elegidos en Studio.
- Studio y el SDK permiten textos bilingües en paquetes nuevos. Brisa 1.1.0 incluye la esfera brisa y la aplicación ritmo. También se actualizaron Contador, Panel y Principal a 1.1.0. Los textos personalizados antiguos conservan su contenido.
- Dúo, Estado, Horizonte, Medianoche y Pulso pasan a las pruebas de compatibilidad. La actualización respeta las instalaciones existentes.
- Para actualizar, usa Huge APP y el borrado completo desactivado. Mantén OK desde la esfera, pulsa ↑ y confirma en Language para pasar al español.
- Compilación para Watchy v2.0 y pruebas locales de los dos idiomas, recuperación, paquetes, Studio y preferencias simuladas. Pendientes la validación física del reinicio, el panel móvil, la suspensión y la autonomía.

- Se corrigió la lectura en inglés del Emperador y se acortó el título inglés de la Papisa para conservar el tamaño normal de letra. Se añadieron pruebas de las 22 lecturas de Tarot, los rótulos dinámicos y los límites de los textos declarativos distribuidos.

- Se validan las lecturas del RTC y los estados de Mascota. Se evita mezclar el clima de dos ubicaciones y se corrigen los identificadores del SDK, la distancia localizada y el temporizador del simulador. Se mantienen las particiones. Falta la validación física. [Informe de revisión](INFORME-REVISION-0.9.9.es.md)

## 0.9.8-beta.3 · Instalación y compatibilidad

- El panel de plugins comprueba el formato, la versión instalada y la integridad de paquetes declarativos antes de enviarlos. El reloj mantiene la validación final y verifica los módulos oficiales por SHA-256.
- Las escrituras de configuración y plugins requieren el origen del panel local. El lector distingue componentes declarativos de módulos oficiales y comprueba sus límites antes de mostrarlos.
- El cálculo CRC-32 procesa cuatro bits por paso. El formato de archivos y las particiones se mantienen. Los comentarios del proyecto y la documentación interna de las funciones están en inglés. La interfaz sigue en español.
- Para actualizar, carga el sketch con Huge APP y el borrado completo desactivado. Recarga el panel móvil. Los paquetes instalados en beta 2 siguen siendo compatibles.
- Pruebas locales de 17 archivos y sus copias alteradas, portal, recuperación, señal horaria, simulador y Berry. Pendientes la validación física con el teléfono y la medición de autonomía.

## 0.9.8-beta.2 · Migración de los paquetes oficiales

- Cumbre utiliza V3 declarativo con una esfera interna editable. Mascota, Astro, 18 SEP y Tarot utilizan un subtipo V3 de módulos oficiales verificados por SHA-256. Conservan sus programas RV32 y sus recursos.
- Los cinco paquetes de fábrica pasan a la versión 2.0.0. Al actualizar AltirOS, el gestor migra los paquetes antiguos instalados y conserva su ranura, activación, esfera seleccionada e inversión de tono. Respeta las desinstalaciones y usa el índice transaccional existente.
- Tanto el SDK como el portal y el simulador reconocen el subtipo oficial. Los paquetes anteriores siguen siendo aceptados por el firmware. Para actualizar usa Huge APP y desactiva el borrado completo de flash.
- La revisión de beta 2 protege las huellas aprobadas durante la generación de módulos. El simulador respeta las modificaciones de Cumbre durante la migración. El panel web identifica Cumbre como esfera y oculta el contador de aplicaciones en paquetes sin aplicaciones.
- Pruebas locales de almacenamiento, recuperación, migración y validación de 17 paquetes. Se comprobaron el reintento tras fallos de escritura y falta de espacio, y la conservación de una Cumbre modificada. Pendiente comprobar en el reloj físico la migración de cada módulo, sus datos y su autonomía.

## 0.9.8-beta.1.1 · Elementos configurables de Studio

- Studio exige un identificador para las esferas nuevas y admite recorte circular de imágenes con zoom y posición ajustables.
- Studio permite redimensionar elementos desde las cuatro esquinas, con deshacer y escalas compatibles.
- Studio crea esferas analógicas, digitales o mixtas. Incluye un dial configurable y el ejemplo [Órbita](Plugins/Orbita.altiro).

- Añade guías de alineación, fechas y horas de prueba, círculos, fase lunar por hemisferio, 14 iconos, ocho fuentes de progreso y más formatos de fecha y hora. Incluye la esfera [Selene](Plugins/Selene.altiro).
- El reloj calcula directamente los minutos restantes, el porcentaje del día y los indicadores del panel de estado. Las tres capas se pueden combinar. El máximo por componente pasa a 96 capas y 240.000 píxeles de dibujo acumulado. El tamaño sigue limitado a 8 KiB.
- Actualiza el firmware antes de cargar esferas nuevas. Usa Huge APP y mantén desactivado el borrado completo. Los archivos previos siguen siendo compatibles.
- Compilación para Watchy v2.0 y pruebas locales del SDK, el simulador, la validación y el almacenamiento. Pendiente la prueba en hardware de esta actualización.

## 0.9.8-beta.1 · AltirOS Studio

- Studio identifica las capas Berry en la lista y el selector, indica cuál está en uso y evita añadir una segunda. Los avisos de validación distinguen los problemas de hora y dimensiones.
- El simulador incorpora un editor de esferas por capas con vista previa monocroma, fotos, tipografía Pixel o LCD para la hora, importación V1 y extracción de esferas V3. Exporta archivos V1 independientes.
- El firmware, el simulador y el SDK incorporan cuatro iconos independientes de estado. Para usarlos actualiza con Huge APP y borrado completo desactivado. Los paquetes existentes se conservan.
- Brisa y Ritmo se comprobaron en Watchy durante la alfa 3. En esta beta se verificaron compilación, dibujo local, exportación, reimportación y validación de paquetes. Quedan pendientes la revisión visual en navegador y la prueba física de las nuevas esferas.

## 0.9.8-alpha.3 · SDK para crear plugins

- El SDK crea proyectos JSON, genera archivos V3 y permite validar e inspeccionar paquetes V1, V2 oficiales y V3. Incluye el ejemplo editable Brisa con la aplicación Ritmo.
- Los paquetes V3 generados funcionan desde la alfa 2. Para actualizar el firmware conserva Huge APP y el borrado completo desactivado. Para usar el SDK en el ordenador se requieren Python 3 y un compilador C++17.
- Se comprobó la compilación para Watchy v2.0, la validación de 15 paquetes, el rechazo de datos dañados y la navegación de Brisa y Ritmo en el simulador. Pendiente la prueba física de Brisa.

## 0.9.8-alpha.2 · Esferas independientes, paquetes V3 y señal horaria

- Activar una esfera la añade al selector sin modificar la pantalla de inicio. Varias esferas pueden permanecer activas. Las independientes instaladas anteriormente quedan disponibles y se conserva la elección actual.
- [Dúo](tests/fixtures/Duo.altiro) agrupa dos aplicaciones, dos esferas e iconos. El contador se guarda desde el reloj o el panel web. Los paquetes V1 y V2 siguen funcionando.
- La señal horaria admite tramos personalizados, incluso de un día a otro. Se conserva el modo anterior y el intervalo inicial de 08 a 21.
- Para actualizar, conserva Huge APP y el borrado completo desactivado. Instala Dúo después de actualizar. Antes de volver a una versión anterior elimina los paquetes V3 y reactiva las esferas independientes, ya que los gestores anteriores desconocen esos registros.
- Pruebas locales de compilación, almacenamiento, validación, horarios, portal, Berry y simulador. Pendiente la prueba de esta alfa en el reloj.

## 0.9.8-alpha.1 · API inicial de Berry

- Añade lecturas de estados, hora, batería, actividad, clima y Luna, y dibujo de dos filas, píxeles, rectángulos rellenos y texto mediante Berry en la esfera opcional Estado.
- Mantiene los formatos anteriores. La actualización utiliza Huge APP con el borrado completo desactivado. Las pruebas locales cubren las 16 combinaciones de indicadores.
- Pulso incorpora navegación, texto normal y negrita, líneas, círculos, icono, barra de progreso y vibración limitada. Estado deja de dibujar fuera de su área. Se descartan los dibujos incompletos y se intenta desactivar el plugin tras tres fallos consecutivos de ejecución.
- Los cuatro indicadores de Estado se validaron en el Watchy. Pulso se verificó en el simulador. Los programas Berry de esta alfa están incluidos en el firmware.

## 0.9.7 · Componentes compartidos

- Un paquete de tipo 4 ofrece una esfera y una app de hasta cuatro páginas. Comparten permisos, recursos, inversión de tono, activación y eliminación.
- [Horizonte](tests/fixtures/Horizonte.altiro) añade pasos, Luna, temperatura guardada y avance del día con Berry. Instalación opcional. Se conservan los cinco paquetes originales y el esquema de particiones.
- La actualización utiliza Huge APP con el borrado completo desactivado. La vuelta a versiones anteriores requiere eliminar primero los paquetes combinados.
- Compilación, simulador, validación de manifiestos y pruebas locales de almacenamiento superadas. La esfera y la aplicación Horizonte funcionaron en el Watchy.

## 0.9.6 · Primera integración de Berry

- Motor Berry con una expresión autorizada para esferas y aplicaciones de formato 1. [Medianoche](tests/fixtures/Medianoche.altiro) es opcional. Se conservan los cinco paquetes de fábrica y las particiones.
- Medianoche requiere instalar primero el firmware 0.9.6 o posterior. Los plugins anteriores siguen siendo compatibles. No se admiten scripts libres.
- El banco de seguridad independiente superó 13 casos en el Watchy. Se probaron localmente los 1440 minutos, el validador, el almacenamiento y el simulador. Se confirmó el funcionamiento de Medianoche en el reloj.

## 0.9.5 · Seguridad y recuperación

- La limpieza se detiene si faltan metadatos necesarios o falla la lectura del directorio. Recuperación avisa si falta la réplica del índice.
- El panel valida el paquete antes de modificarlo. Recarga las pestañas de Plugins abiertas antes de actualizar. Ajustes iniciales comprueba el guardado antes de mostrar «Listo». [Informe de revisión y pruebas](INFORME-REVISION-0.9.5.md).

- Modo seguro manual con Atrás + OK al arrancar y automático tras tres reinicios consecutivos detectados por pánico o vigilancia. Los plugins quedan en pausa.
- Ajustes → Sistema → Recuperación incorpora desactivación conjunta, recuperación de los cinco paquetes originales, limpieza de restos, ajustes iniciales y restablecimiento de fábrica con dos confirmaciones.
- Copia redundante del índice con comprobación CRC. Se protege la escritura si fallan las dos copias. Mensajes diferenciados para permisos, formato, tamaño, integridad y versión.
- Personalización y Plugins muestran ocupación, reserva, espacio disponible y contadores. El simulador incorpora la navegación y confirmaciones de Recuperación.
- Al actualizar desde 0.9.4 conserva Huge APP y desactiva el borrado completo. La lectura de la copia redundante requiere un índice publicado válido en NVS.
- Compilado para Watchy v2.0. Se probaron almacenamiento simulado, cancelación, actualización fallida, índice corrupto, espacio bajo y panel web local.

## 0.9.4 · Aplicaciones externas

- Cumbre se instala activa por defecto. Mascota, Astro, 18 SEP y Tarot se instalan desactivados. Cada módulo incluye sus esferas y se administra desde el reloj o el teléfono.
- Catálogo dinámico con migración del registro anterior, avisos de espacio en Personalización y Plugins, y comprobación de tamaño antes del envío. Se mantiene el formato 1 y se añade el formato 2 para módulos verificados.
- La actualización utiliza Huge APP con el borrado completo desactivado. Las versiones anteriores no leen los cambios del nuevo catálogo. Se probaron el primer inicio, la persistencia, el borrado, los errores de escritura y 275 paquetes en almacenamiento simulado.

- Ajustes → Plugins permite activar, desactivar y eliminar paquetes externos desde los botones del reloj y el simulador. El borrado requiere confirmación.
- Menú dinámico con aplicaciones declarativas de hasta cuatro páginas y un modo contador. Incluye paquetes independientes Contador y Panel.
- El gestor permite activar varias aplicaciones, ocultarlas, invertir el tono y elegir el paso del contador. Mantener OK dentro de una aplicación abre sus ajustes.
- Aplicaciones y esferas comparten el espacio de archivos disponible.
- Simulador con carga de aplicaciones por sesión y guía ilustrada. Pruebas locales con almacenamiento simulado.

## 0.9.3 · Selector unificado

- El portal recupera red, ciudad, coordenadas y UTC sin revelar la clave. Personalización vuelve a leer los ajustes al regresar a la página. Se conserva la caché del clima al cambiar solo la red.

- Las esferas externas se incorporan al selector con nombre, vista previa, contador dinámico y activación mediante OK. Se conserva la selección al volver al menú.
- Nueva operación de hora de siete segmentos en el reloj y el simulador. Variantes externas de Principal y Clásica, conservando los originales y la esfera de respaldo.
- El simulador admite hasta ocho archivos externos por sesión. Se verificaron localmente actualización, selección y eliminación con huecos en el catálogo.
- La actualización conserva los paquetes de la 0.9.2 al usar Huge APP con el borrado completo desactivado.

## 0.9.2 · Gestor de esferas externas

- Panel local para instalar hasta ocho paquetes `.altiro`, actualizarlos, invertir el tono, activar uno, desactivarlo y eliminarlo. Comprobación de versión, permisos, integridad y espacio. Escritura y lectura en una ubicación alternativa antes de cambiar el catálogo.
- Clima incorpora la máxima y la mínima del día. Tras actualizar, sincroniza por WiFi para renovar la caché. Se mantiene el pronóstico de tres días.
- Cronómetro y marcas con centésimas en formato `HH:MM:SS:XX`. La pantalla se actualiza al pulsar botones.
- Ajustes visuales en Analógica, Compañero, Cuenta regresiva, Principal, Clásica, Resumen, Lunar y Actividad. Retoque de Minimal. Se mantienen Pixel, Terminal, Tarot y Cumbre.
- Retirada la esfera de Pikachu y su imagen del firmware y el simulador. Si estaba seleccionada se abre Minimal. Se mantienen los demás identificadores.
- Guía ilustrada de instalación, licencia MIT para el código propio y actualización del historial.
- Compilación y pruebas locales completadas.

## 0.9.1 · Primer plugin

Formato binario declarativo `.altiro`, manifiesto, permisos, eventos, diez operaciones de dibujo y verificación CRC-32. Se incorpora Cumbre con un paisaje monocromático, su generador en Python y la vista previa de archivos en el navegador.

## 0.9.0 · Arquitectura modular

Registro de 17 módulos internos. Sistema → Archivos permite consultar el espacio de SPIFFS y comprobar la escritura, lectura y recuperación de una marca temporal. Se conserva la distribución Huge APP.

## 0.8.1 · Diagnóstico y autonomía

Medición de memoria durante el dibujo, WiFi y HTTPS. Prueba manual de descarga, detección de posibles recargas y reutilización del lienzo de vista previa.

## 0.8.0 · Tarot y personalización

- Galería de 22 arcanos, carta fija o diaria y esfera de Tarot. La edición completa refinó las ilustraciones.
- Personalización de esferas, franjas de información, orden del menú y atajos desde el teléfono.
- Reorganización de Ajustes, revisión de iconos y bandera chilena en 18 SEP. Pronóstico de tres días, repetición del temporizador y documentación de uso.

## 0.7.2 · Acceso por QR

Código QR para entrar a la red temporal desde el teléfono sin transcribir la contraseña.

## 0.7.1 · Ciudad configurable

Selección de ciudad desde el portal, búsqueda de coordenadas y uso de la ubicación en Clima y Astro.

## 0.7.0 · Astronomía

Fases lunares, salida y puesta del Sol y de la Luna y crepúsculos con cálculos locales.

## 0.6.2 · Sincronización

Pantallas de progreso y resultado, consulta de la hora con segundos y contraseña temporal aleatoria.

## 0.6.1 · Conexión desde el teléfono

Ajustes de acceso y respuesta del portal. La pantalla de WiFi permanece disponible durante la configuración.

## 0.6.0 · WiFi y clima

Red temporal del reloj, formulario web de configuración, sincronización de hora por Internet y condiciones meteorológicas de Open-Meteo.

## 0.5.0 · Actividad

Lectura del BMA423, pasos, historial, meta diaria y estimaciones de distancia y calorías. Esfera de actividad y seguimiento de batería.

## 0.4.1 · Aviso del temporizador

Tres pares de vibraciones breves separados por medio segundo. Una pulsación cancela el resto del aviso.

## 0.4.0 · Herramientas de tiempo

Calendario mensual, alarmas y repeticiones, cronómetro con marcas, temporizador editable y señal horaria configurable.

## 0.3.1 · Legibilidad

Mejoras de Pixel con paisaje diurno y nocturno, soporte de la ñ y las tildes, corrección de la posición de los botones en Pruebas y refresco completo predeterminado de 30 minutos.

## 0.3.0 · Ajustes y diagnóstico

Accesos directos, opciones de pantalla, vibración, batería, pruebas físicas y datos del sistema.

## 0.2.1 · Esferas

Recuperación de diseños del simulador, ajuste de la tipografía de Terminal y manecillas analógicas por encima de las subesferas.

## 0.2 · Primer firmware

Adaptación al Watchy v2.0, navegación con cuatro botones, esferas, mascotas y edición del nombre en el reloj.

## 0.1 · Prototipo

Simulador local de tinta electrónica, personalización, avance del tiempo, fases lunares, temporizador y tres razas de mascotas con cuidados y evolución. Actualización de la hora por minuto y retorno a la esfera tras dos minutos de inactividad.
