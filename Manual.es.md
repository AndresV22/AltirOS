# AltirOS 0.9.10-alpha.3 · Manual de usuario

[English](Manual.md) | **Español**

## Crear una aplicación

Abre AltirOS.html en un navegador y elige **Crear aplicación**. Empieza con el contador o elige **Vasos**. Prueba las flechas, guarda con OK y pulsa Atrás para volver a abrir con el valor guardado. Los valores de prueba duran la sesión. La exportación usa el valor inicial.

Elige un elemento y pulsa Añadir. Arrástralo sobre el lienzo para cambiar sus coordenadas. Edita el texto, la escala y las acciones de los botones en el código Berry. La vista previa sigue el idioma seleccionado. Los dibujos con coordenadas calculadas se posicionan desde el código.

Introduce un ID corto en minúsculas. Usa un nombre distinto para cada componente. **Añadir esfera** adjunta hasta 3 esferas compatibles exportadas desde Studio. Pulsa **Exportar .altiro**. En Pruebas carga el paquete y abre la aplicación desde el menú del reloj. Sus esferas aparecen en el selector. Para actualizar un paquete instalado, impórtalo, conserva sus identificadores y el orden de los componentes y aumenta la versión.

## Probar Vasos en el reloj

Transfiere [Vasos](SDK/vasos.altiro) al teléfono. Instálalo desde Plugins en el panel WiFi. Activa el paquete vasos-berry si es necesario. Abre vasos desde el menú del reloj. La barra indica el avance hacia la meta diaria. Arriba y Abajo modifican el contador entre 0 y 63. Pulsa OK para guardar y Atrás para salir. Vuelve a abrir la aplicación para comprobar el valor. Sal sin pulsar OK para descartar cambios. La meta predeterminada es 8. El reinicio diario viene activado.

1. Carga primero el firmware 0.9.10-alpha.3. Instala Vasos 1.1.0 sobre 1.0.0 para conservar el contador guardado.
2. Abre Ajustes → Plugins → vasos-berry. Pulsa OK y elige Ajustes. Selecciona la meta de 1 a 63 con las flechas. Pulsa OK, activa o desactiva el reinicio diario y pulsa OK para guardar.
3. En Esferas selecciona hidratacion. Guarda un vaso en vasos y vuelve al inicio. La fracción y la barra usan el contador guardado. Al alcanzar la meta aparece una marca de verificación. El reinicio se aplica la primera vez que el reloj consulta el paquete en una fecha local posterior.

En Crear aplicación → Vasos, cambia el contador y pulsa OK. Pulsa hidratacion para ver la esfera o Crear esfera para añadir un diseño. Elige Valor de la aplicación, Meta de la aplicación, Valor / meta, Barra de la aplicación o Texto dinámico. Prueba `{count} / {goal}`. Para una imagen elige Mostrar al alcanzar la meta. Pulsa Guardar en aplicación, aumenta la versión si actualizas y exporta el paquete. Una meta inicial de 0 desactiva los ajustes de meta. Las preferencias guardadas prevalecen sobre los valores iniciales de una actualización.

Desde la esfera, pulsa **OK** para abrir el menú o mantenlo pulsado para entrar en Ajustes. Usa los botones de la derecha para desplazarte y el superior izquierdo para volver.

[Instalar AltirOS](README.es.md#instalación-en-el-reloj) · [Configurar WiFi y clima](#primera-conexión-desde-el-celular) · [Gestionar plugins](#gestionar-plugins-desde-el-reloj) · [Recuperación](#recuperación)

## Cambiar el idioma

La primera vez que inicias la versión 0.9.10-alpha.3, el idioma es inglés si no hay una elección guardada. Los pasos de este manual usan los nombres en español.

1. Desde la esfera, mantén pulsado **OK** (abajo a la izquierda) para abrir **Settings**.
2. Desde la primera fila pulsa **↑** una vez. La última fila es **Language**.
3. Pulsa **OK**. Verás **Idioma** y **Español**. Vuelve con **Atrás**. Para regresar al inglés, repite estos pasos.

El reloj recuerda el idioma al reiniciar. El panel WiFi sigue al reloj al volver a abrirlo. En **AltirOS.html**, usa **Español** o **English** en la parte superior del simulador o dentro de Studio. El cambio se aplica sin cerrar el diseño. El navegador guarda su preferencia para ese archivo si el almacenamiento local está permitido. Al mover el HTML o cambiar de navegador puede ser necesario elegir el idioma de nuevo.

En inglés, el viernes 18 de septiembre aparece como **FRI SEP 18** o **09/18**. En español se muestra como **VIE 18 SEP** o **18/09**. El calendario empieza el lunes en ambos idiomas. El cambio de idioma conserva el formato de 12 o 24 horas, la zona horaria y los formatos de fecha elegidos explícitamente en Studio.

## Instalar desde el teléfono

En el navegador del teléfono, abre [Plugins](http://192.168.4.1/plugins) y pulsa **Revisar paquete**. Si ya tienes la misma versión o una posterior, el panel muestra cuál está instalada. Para conservar dos diseños de Studio, exporta el segundo con otro identificador. Para reemplazar uno, conserva su identificador y aumenta su versión.

Si el panel detecta un archivo dañado, vuelve a descargarlo o expórtalo de nuevo. El reloj comprueba los módulos oficiales al recibirlos. Espera el mensaje de confirmación antes de desconectarte. Si el navegador impide guardar, abre [el panel local](http://192.168.4.1/) directamente en Chrome o Safari y recarga la página.

## Energía y botones

Abre **Ajustes → Energía**, justo antes de Plugins. También puedes mantener **Atrás + Arriba + Abajo** durante 3 segundos fuera del portal y de la prueba de botones. Elige Reiniciar o Apagar con las flechas y pulsa OK. La confirmación comienza en Cancelar. Pulsa una flecha para seleccionar Confirmar y luego OK. Atrás cancela.

Apagar usa reposo profundo. Pulsa OK para volver a encender. La pantalla de tinta electrónica conserva el aviso y la batería sigue conectada. No sonarán las alarmas mientras esté apagado. Tanto reiniciar como apagar descartan cronómetros, temporizadores y avisos pospuestos en curso. Los ajustes guardados se conservan.

En **Ajustes → Pruebas → Botones**, el relleno indica la pulsación y desaparece al soltar tras el refresco de la pantalla. El contador recuerda los 4 botones probados. Mantén Atrás para salir.

El reloj comprueba la escritura del idioma al seleccionarlo. Si falla, muestra un error y vuelve al idioma anterior. Al actualizar, conserva la partición Huge APP y deja el borrado completo desactivado. El idioma de Studio se guarda por separado en el navegador.

## Navegación

| Botón | Desde la esfera | Dentro del menú |
|---|---|---|
| Superior izquierdo | Sistema | Atrás |
| Superior derecho | Esferas | Anterior |
| Inferior izquierdo | Aplicaciones | OK |
| Inferior derecho | Atajo configurable en Ajustes → Abajo | Siguiente |

Mantén OK unos 0,65 s para abrir Ajustes y mantén Atrás para volver al inicio. Mantén ambas flechas durante tres segundos para ver los créditos. Para una pulsación corta, suelta el botón y espera a que termine el refresco.

- **Aplicaciones.** Las flechas recorren el menú por filas. Desde el primer icono, Arriba lleva al último. El número de páginas depende de las aplicaciones visibles.
- **Ajustes → WiFi, Pruebas y Sistema.** Desde el primer ajuste pulsa Arriba una vez para Idioma, dos para Sistema, tres para Pruebas y cuatro para WiFi. En Pruebas puedes comprobar los cuatro botones y la vibración. Sistema muestra el diagnóstico. Atrás regresa al ajuste que abriste.
- **Esferas.** Las flechas muestran una vista previa. OK aplica el diseño y Atrás cancela. Con los cinco paquetes de fábrica activos hay trece diseños.
- **Ajustes.** Las flechas seleccionan la fila y OK cambia el valor. Hay formatos de 12 y 24 horas, tema claro u oscuro, vibración apagada, corta, doble o larga, y tres accesos configurables. El refresco completo se efectúa tras 5, 15, 30 o 60 cambios de minuto en la esfera. La opción inicial es 30. Si ya había un intervalo guardado se respeta. Para pasar de 15 a 30, abre Ajustes → Refresco y pulsa OK una vez. No genera fotogramas adicionales.
- **Ajustes → Fecha y hora.** Ajusta año, mes, día, hora de 0 a 23 y minutos. Solo el último OK escribe en el RTC. El cálculo lunar usa el último desfase guardado con el clima o, en su defecto, el configurado. Sin configurar usa UTC−3.
- **Mascota.** Alimenta y limpia una vez por día. Solo la raza activa envejece. A los 3 días pasa a joven y a los 7 a adulta. Cuatro días seguidos sin comer o sin limpiar provocan la muerte. Las opciones Nombre y Adoptar permiten escribir hasta cinco letras, incluida Ñ. Elige con las flechas, confirma la letra con OK y pulsa de nuevo OK en FIN para guardar. Atrás borra o cancela si no hay letras.
- **Suspensión.** La esfera se actualiza al cambiar de minuto. WiFi y su portal permanecen abiertos hasta que sales. Las demás pantallas vuelven al inicio pasados dos minutos sin pulsaciones. El reloj duerme entre eventos.

## Menú de aplicaciones

![Ejemplos con datos simulados](Pantallas.png)

La tabla muestra el orden con los cuatro módulos activados. Con la configuración de fábrica solo se muestran las nueve aplicaciones básicas.

| Página | Izquierda | Centro | Derecha |
|---|---|---|---|
| 1 · primera fila | Esferas | Alarmas | Crono |
| 1 · segunda fila | Timer | Calendario | Astro |
| 1 · tercera fila | Actividad | Clima | Mascota |
| 2 · primera fila | 18 SEP | Batería | Tarot |
| 2 · segunda fila | Ajustes | | |

18 SEP muestra los días que faltan para las Fiestas Patrias. Busca la bandera chilena. Para recuperar aplicaciones ocultas entra en Ajustes → Menú visible.

## Primera conexión desde el celular

Si la red y la ciudad ya están guardadas, abre **Ajustes → WiFi → Sincronizar**. Para configurar el reloj por primera vez o cambiar esos datos, sigue estos pasos.

![Configuración WiFi](WiFi.png)

1. **En el reloj**, abre **Ajustes → WiFi → Configurar**. Pulsa Arriba para mostrar el QR. Cada sesión genera una clave nueva de 12 caracteres.
2. **En el teléfono**, escanea el QR y acepta seguir conectado a la red AltirOS aunque aparezca el aviso de que no hay Internet. Si la conexión falla, olvida la red anterior y vuelve a escanear el QR. Abre [el panel local](http://192.168.4.1/) en el navegador.
3. **En el panel**, escribe el nombre y la contraseña de tu red de 2,4 GHz. Si ya está guardada, deja la contraseña vacía para conservarla. Escribe el nombre de la ciudad chilena o elígela entre las sugerencias. Para una ubicación fuera de Chile o si hay varias ciudades con el mismo nombre, abre **Coordenadas y zona horaria**. La latitud y la longitud tienen prioridad sobre la búsqueda por nombre.
4. **En el teléfono**, pulsa **Guardar en el reloj** y espera la confirmación. El reloj comprobará la conexión al sincronizar. **En el reloj**, pulsa Atrás para salir del QR y vuelve a pulsarlo desde la pantalla de la clave para cerrar la red temporal.
5. Elige Sincronizar y pulsa OK. «Sincronizando» aparece antes de encender el WiFi. El reloj consulta la hora UTC por NTP y el clima por HTTPS. Puede tardar más de diez segundos y los botones no se procesan durante la operación. Una vez comprobada la lectura del reloj interno, aparece «Sincronizado» con hora y fecha. Si hay un error, OK reintenta y Atrás vuelve al menú anterior. Vuelve a sincronizar al cambiar el horario de verano.
6. En Clima consulta temperatura, máxima y mínima del día, sensación térmica y humedad. Si los datos son de ayer o faltan los extremos, pulsa OK para actualizar. Abajo muestra el viento. Desde la primera pantalla, Arriba abre el pronóstico. El pie muestra la fecha y hora de descarga. OK actualiza clima y hora. Si falla la red se conserva la lectura anterior para la misma configuración. Reemplazar el perfil elimina la caché del clima.

### Pronóstico sin conexión

Sincroniza una vez para renovar el pronóstico. Pulsa OK en Clima o abre Ajustes → WiFi → Sincronizar. En Clima, pulsa Arriba para ver los tres días siguientes al de la descarga. Abajo vuelve a las condiciones actuales.

Cada fila indica día y mes, mínima y máxima en °C, estado del cielo y probabilidad máxima de precipitación durante el día. Por ejemplo, «9/22 C» indica una mínima de 9 °C y una máxima de 22 °C. El porcentaje es una probabilidad, no una cantidad de agua. Los datos son estimaciones de [Open-Meteo](https://open-meteo.com/en/docs).

El reloj conserva los datos al apagar el WiFi. Si aparece «Desactualizado», comprueba las fechas y pulsa OK para renovar. Si aparece «Sin pronóstico», la última respuesta no contenía tres días completos. Puedes seguir viendo las condiciones actuales.

### Comprobar la hora

Desde «Sincronizado» pulsa OK o entra directamente en WiFi → Ver segundos. Cada pulsación corta de OK lee de nuevo la hora del reloj interno, incluidos los segundos, sin abrir WiFi. La pantalla de tinta electrónica conserva la última lectura hasta la siguiente pulsación o el retorno al inicio. La actualización visual introduce una pequeña demora. Atrás vuelve a WiFi o Clima según el origen.

### Contraseñas

El QR se genera en el reloj y contiene el nombre de la red temporal y su clave. Evita compartir una foto del código mientras la red siga abierta. Mostrar y ocultar el QR mantiene la misma clave. El QR del simulador solo sirve para probar la interfaz.

La clave del portal se genera al iniciar cada sesión. La versión 0.6.2 elimina la clave fija de la 0.6.1 al iniciar. El perfil WiFi doméstico se conserva y no se incluye en el ZIP. Para compartir el código usa el ZIP del proyecto y evita distribuir copias de la memoria flash del reloj.

El portal solo se abre al pedirlo. El formulario usa HTTP dentro de la red temporal protegida. La contraseña se guarda en las preferencias locales de la placa, sin cifrado adicional de AltirOS. No se muestra en la esfera ni se incorpora al código. Al sincronizar, el ESP32 consulta pool.ntp.org o time.google.com y envía las coordenadas a [Open-Meteo](https://open-meteo.com/en/docs) mediante HTTPS con validación del certificado. Para 26 ciudades, entre ellas Villarrica, el firmware ya tiene coordenadas aproximadas. Para otros nombres envía el nombre al [buscador de Open-Meteo](https://open-meteo.com/en/docs/geocoding-api) al sincronizar. Busca una localidad chilena con nombre coincidente entre los primeros cinco resultados y guarda las coordenadas si hay una única coincidencia. Si aparece «Revisa ciudad o coordenadas», corrige el nombre o indica las coordenadas manualmente. La clave y el nombre de tu red no se envían a Open-Meteo. Los datos meteorológicos son estimaciones de modelos. El reloj los consulta al sincronizar manualmente y muestra la última descarga guardada. El clima procede de [Open-Meteo](https://open-meteo.com/) con licencia [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Se redondean los datos y se traducen los códigos meteorológicos.

### Si el formulario tarda en abrir

Comprueba que el celular siga conectado a AltirOS, incluso si avisa que no hay internet. Usa la dirección HTTP completa, sin HTTPS, desde la barra de direcciones. Si utilizas una VPN que impide conexiones locales, permite el acceso a la red local. Para reiniciar el portal pulsa Atrás y vuelve a Configurar.

### Si no se actualiza

- «Revisa la red y la clave» indica que no se pudo establecer la conexión. Repite Configurar y comprueba que la red sea de 2,4 GHz.
- «Revisa el reloj interno» indica que no se pudo confirmar la hora en el RTC. Comprueba la lectura en Sistema y reintenta.
- «Sin respuesta NTP» indica que falló la sincronización. Se conserva la hora del RTC y se omite la consulta HTTPS.
- «Solo hora» indica que NTP funcionó y falló el clima. Se aplicó la zona UTC de respaldo indicada en el formulario. Comprueba el desfase de la hora local.
- «Hay un aviso cercano» indica que una alarma o temporizador podría vencer durante la conexión. Reintenta después del aviso.
- En el simulador, WiFi y Clima reproducen los pasos con datos locales de ejemplo. OK simula el guardado y Atrás cierra el portal. No introduzcas contraseñas reales en el simulador.

## Funciones de tiempo

La pantalla mantiene la última lectura. Para consultar un contador en marcha, pulsa Arriba. Al salir con Atrás o volver al inicio por inactividad, los contadores siguen en marcha. Puedes asignar estas tres herramientas a los accesos directos de Ajustes.

### Alarmas

Elige una de las ocho con las flechas. OK abre el editor. Ajusta hora en formato de 24 horas, minutos, repetición y estado. Las flechas cambian el valor y OK avanza. En el último campo selecciona Activada y pulsa OK para guardar. Atrás retrocede y desde las horas cancela la edición.

Puedes elegir una vez, diaria, lunes a viernes, fin de semana o un día concreto de la semana. Una alarma de una vez se desactiva cuando suena. Programa un minuto futuro. Las alarmas y la señal horaria requieren que la fecha y la hora del reloj estén bien ajustadas.

Al sonar sentirás tres pulsos largos. Pulsa cualquier botón para ver los números de las alarmas pendientes. OK las pospone cinco minutos desde la pulsación y Atrás las descarta. Al volver al inicio sin elegir, el aviso sigue pendiente. Editar y guardar una alarma cancela su aplazamiento.

### Cronómetro

La lectura y las marcas muestran horas, minutos, segundos y centésimas. Por ejemplo, `00:01:15:45` significa un minuto, 15 segundos y 45 centésimas. La pantalla permanece quieta entre consultas. Las dos cifras indican la resolución visual. La precisión tras el sueño profundo aún requiere medición.


OK inicia, pausa o reanuda. En marcha, Abajo guarda el tiempo acumulado como marca. Se conservan las ocho últimas, con la más reciente en la posición 1. En pausa, Arriba recorre las marcas y Abajo borra el tiempo y las marcas. Tanto la lectura como las marcas muestran los segundos completos seguidos de las centésimas.

### Temporizador

Con el contador detenido, pulsa Abajo. Arriba suma y Abajo resta. OK avanza por horas, minutos y segundos. El último OK guarda una duración entre 00:00:01 y 99:59:59. Atrás vuelve al campo anterior o cancela desde las horas. Pulsa OK otra vez para iniciar. OK también pausa o reanuda. En pausa, Abajo permite editar el tiempo restante y Arriba recupera la duración guardada.

Al terminar sentirás tres pares de pulsos cortos, separados por medio segundo entre pares. Cualquier botón detiene el aviso, incluso en las pausas. Esa pulsación solo silencia el aviso. Si Timer está abierto, al terminar o silenciar el aviso aparece «Finalizado» y «OK repetir». Pulsa OK para iniciar otra cuenta con la misma duración. Si estás en otra pantalla, abre Timer para repetir.

### Señal horaria y memoria

Mantén **OK** y abre **Ajustes → Señal horaria**. La señal emite un pulso corto a la hora en punto.

1. Con las flechas elige **Apagada** (valor inicial), **Todo el día** o **Por horario**. Pulsa **OK**.
2. Si elegiste **Por horario**, ajusta la primera hora con las flechas y pulsa **OK**. Repite con la última hora para guardar. **Atrás** cancela la edición.

El intervalo inicial incluye las 08:00 y las 21:00. De 22 a 02 suena a las 22, 23, 00, 01 y 02. Si las dos horas coinciden, solo suena una vez al día. El indicador S de Estado significa que la función está habilitada, incluso fuera del horario elegido.

Los avisos funcionan aunque la vibración de los botones esté apagada. Si coinciden, prevalece el patrón de alarma, luego el de temporizador y finalmente el de la hora.

La memoria flash conserva alarmas, duración elegida y señal horaria. Las cuentas en curso, marcas y aplazamientos sobreviven al sueño profundo, pero se pierden al reiniciar o cortar la alimentación. En el simulador revisa el último aviso en Pruebas. Usa +1 segundo, +1 min o +1 hora para avanzar. Cambiar de fecha con los botones de días mantiene el tiempo restante.

## Calendario, actividad y batería

- En Calendario usa Arriba y Abajo para cambiar de mes entre 2000 y 2099. OK vuelve al mes actual. La semana comienza el lunes. Hoy se destaca en negro en el tema claro. La semana ISO corresponde a hoy.
- En Esferas selecciona Actividad. Mantén OK para abrir Ajustes. Meta de pasos comienza en 8.000 y Paso en cm en 75. Mide la distancia de diez pasos normales y divide los centímetros por diez. OK recorre los valores de 40 a 120 cm de cinco en cinco.
- En Peso en kg pulsa OK. La primera flecha propone 70 kg para iniciar la edición. Ajusta el valor con las flechas y confirma con OK. Atrás cancela. Sin peso guardado se muestra «-- kcal». El peso queda en el dispositivo. El simulador tiene ajustes independientes.
- La distancia usa el recuento de pasos multiplicado por la longitud de un paso. Las kcal estiman gasto activo al caminar con un coeficiente de 2,4 J/kg/m, basado en el promedio neto de adultos jóvenes de [esta revisión](https://pubmed.ncbi.nlm.nih.gov/31292471/). El valor real varía con el ritmo, la pendiente y la persona. No incluye el gasto en reposo.
- En Actividad pulsa OK para alternar hoy y siete días. La línea discontinua indica la meta. Un guion indica un día sin lecturas. El sensor cuenta entre despertares y el reloj separa los días a medianoche. Guarda cortes horarios en flash. Tras un reinicio se puede perder la fracción de hora más reciente.
- En Batería el gráfico abarca 24 h con una muestra cada hora. La autonomía se extrapola con al menos seis horas seguidas y cinco puntos de caída. El voltaje, la carga por USB y el divisor del clon afectan la estimación. Batería baja parte apagada. Ajusta el umbral en incrementos de 5 % hasta 30 %. Vibra una vez y se rearma al subir cinco puntos por encima del umbral.
- Minimal y Actividad muestran ALM para alarmas, CRO para cronómetro, TMR para temporizador y BAT! para batería baja. Ajustes → Menú visible permite ocultar aplicaciones. Ajustes siempre queda accesible. Los atajos directos siguen funcionando.
- Se incluye el controlador Bosch de Watchy en src/bosch. En el simulador, Pruebas usa datos de ejemplo que puedes cambiar.

## Personalizar desde el celular

1. Mantén OK y abre WiFi → Configurar. Conéctate a la red temporal del reloj mediante la clave o el QR de Arriba. Desde el QR pulsa Atrás una vez para volver a la clave.
2. En Chrome o Safari, fuera de la ventana automática del WiFi, abre [el panel de diseño](http://192.168.4.1/estilo) o pulsa Personalizar en la página principal. Usa el navegador completo si el asistente de conexión del teléfono no ejecuta JavaScript. No necesitas configurar la red doméstica para editar el diseño.
3. Selecciona una esfera. Configura contraste, texto normal o negrita y una franja inferior opcional con batería, pasos, clima guardado o iluminación lunar. La negrita afecta a texto digital compatible, sin alterar dibujos ni agujas. Cambia entre esferas para editar otras. La última seleccionada queda activa.
4. Si activaste Tarot, elige una carta fija o diaria. Después, asigna los tres atajos y mueve las aplicaciones con Subir y Bajar. Para recuperar los valores iniciales pulsa Restablecer diseño y atajos. Esta acción conserva mascotas, alarmas, WiFi y visibilidad del menú.
5. Pulsa Guardar personalización. Espera la confirmación y pulsa Atrás desde la clave en el reloj. Al cerrar la red se aplican los cambios. Regresa a la esfera para verlos.

En AltirOS.html busca Personalización al final de Ajustes. Guarda los cambios con el botón de esa sección. La simulación es local e independiente del reloj.

## Selector de esferas

En Menú → Esferas, las flechas recorren siete diseños básicos, las esferas de aplicaciones activas y las esferas independientes habilitadas. EXT identifica las que dependen de un archivo. OK confirma el diseño. Si falla la lectura, elige Minimal y revisa Archivos.

## Cinco plugins de fábrica

Al encender el reloj por primera vez, verás **Cumbre**. Si ya usabas otra esfera externa se respeta esa elección. Las otras cuatro aplicaciones quedan instaladas y desactivadas. Puedes usarlas sin descargar nada al teléfono.

| Archivo para reinstalar | Estado inicial | Qué incluye |
|---|---|---|
| [Cumbre](Plugins/Cumbre.altiro) | Activo | Esfera de montaña con pasos y meta |
| [Mascota](Plugins/Mascota.altiro) | Desactivado | Cuidados y esferas Mascota y Pixel con la misma mascota |
| [Astro](Plugins/Astro.altiro) | Desactivado | Astronomía y esfera Lunar |
| [18 SEP](Plugins/18SEP.altiro) | Desactivado | Cuenta regresiva y esfera con bandera chilena |
| [Tarot](Plugins/Tarot.altiro) | Desactivado | Galería de 22 cartas y esfera Tarot |

**Activar Mascota.** Mantén OK para abrir Ajustes. Desde Formato pulsa cinco veces Arriba, confirma Plugins y busca mascota con las flechas. Pulsa OK y confirma Activar. En el menú encontrarás Mascota y en Esferas podrás elegir Mascota o Pixel.

## Gestionar plugins desde el reloj

Cada archivo se gestiona como una unidad. Desactivar una aplicación de fábrica oculta sus esferas y pausa el envejecimiento de la mascota si corresponde. Se conservan nombres, cuidados, edades y la selección de carta. Al reactivar el paquete, selecciona la esfera que prefieras. Si desactivas o eliminas un paquete mientras usas una de sus esferas, se selecciona Minimal. Una esfera independiente como Cumbre vuelve a la última esfera del sistema disponible.

El catálogo crece según el espacio y los recursos del reloj. En la web, **Personalización** y **Plugins** avisan al bajar de 64 KiB disponibles. Puedes seguir instalando archivos más pequeños. Si el archivo elegido no cabe, Plugins indica cuánto falta antes de enviarlo. Para recuperar espacio elimina paquetes. Una actualización necesita espacio temporal para guardar la versión nueva antes de retirar la anterior.

![Información de una esfera, opciones y confirmación de borrado](GestionPlugins.png)

Abre **Ajustes → Plugins**. Desde Formato pulsa Arriba cinco veces y luego OK. Con las flechas busca el nombre del paquete. Pulsa OK para ver sus opciones y usa las flechas para elegir.

- **Activar** añade las aplicaciones al menú y las esferas al selector. Puedes habilitar tantas como tengas instaladas. La esfera en uso se mantiene. Para cambiarla, abre **Menú → Esferas**, busca el diseño y pulsa **OK**.
- **Desactivar** conserva el archivo y sus ajustes. La aplicación desaparece del menú. Si desactivas la esfera independiente que estás usando, el reloj vuelve a una esfera integrada. Si desactivas otra, la pantalla de inicio se mantiene. Las esferas de aplicaciones desactivadas se ocultan.
- **Eliminar** abre una confirmación con el nombre del paquete. La selección inicial es Cancelar. Para borrarlo, pulsa Abajo y luego OK. Si era la esfera activa, el reloj vuelve a una esfera disponible. Para recuperarlo tendrás que reinstalar el archivo desde el teléfono.

Atrás permite salir sin confirmar. Aquí solo aparecen archivos externos. Si aparece «Archivo sin borrar», el paquete ya salió del catálogo pero el archivo puede seguir ocupando espacio.

## Instalar y gestionar esferas desde el celular

1. Guarda [Clásica](Plugins/Clasica.altiro) en el teléfono. Si eliminaste [Cumbre](Plugins/Cumbre.altiro), puedes reinstalarla con el mismo procedimiento.
2. En el reloj abre **Ajustes → Sistema** y pulsa Arriba. Si aparece «Sin inicializar» o «Disponible», pulsa OK y espera a que aparezca «Verificado». Si indica «Protegido», detente y consulta el apartado Archivos.
3. Abre **Ajustes → WiFi → Configurar**. Arriba muestra el QR. Conecta el teléfono a la red temporal y conserva la conexión aunque el teléfono avise que no hay Internet.
4. En Chrome o Safari, fuera de la ventana automática del WiFi, abre [Gestionar plugins](http://192.168.4.1/plugins). Selecciona el archivo y pulsa **Revisar paquete**. Comprueba el identificador, la versión y los permisos. Instala solo archivos de procedencia conocida. Se valida su integridad, pero no hay firma de autor.
5. Confirma y espera «Cambios guardados» antes de cerrar la red. **Activar** habilita el paquete. Para cambiar la esfera usa **Menú → Esferas** en el reloj. **Invertir tono** cambia el contraste de esa esfera. **Desactivar** conserva el archivo. **Eliminar** lo retira tras confirmar.
6. Cierra la red con Atrás y regresa a la hora. Elegir una esfera integrada desde el menú del reloj sustituye a la externa en la pantalla de inicio. Si cambias el diseño integrado desde el teléfono, cambia de esfera o desactiva la externa para verlo.

El formato 1 admite hasta 8 KiB por archivo. El formato 2 admite módulos oficiales de hasta 65.535 bytes. Para actualizar usa una versión superior con el mismo identificador y tipo. La versión anterior se conserva si falla la validación.

## Aplicaciones externas

Descarga [Contador](Plugins/Contador.altiro) y [Panel](Plugins/Panel.altiro) y sigue el mismo procedimiento de instalación que para las esferas. En el portal se identifican como «App». Al instalarlas se activan automáticamente. Puedes tener varias aplicaciones activas y varias esferas habilitadas, con una sola seleccionada como inicio. Las aplicaciones aparecen al final del menú, en el orden de sus espacios de almacenamiento. Ocultarlas con **Desactivar** conserva los datos del paquete. **Eliminar** libera su espacio.

![Menú y aplicaciones de ejemplo](Aplicaciones.png)

- **Contador** registra de 0000 a 9999. Arriba suma y Abajo resta. OK abre los ajustes. Con las flechas elige tono, paso o puesta a cero. OK cambia la opción seleccionada. «Poner a cero» borra el conteo inmediatamente.
- **Panel** reúne hora y fecha, pasos y meta, y batería. Cambia de página con las flechas o con OK. Los datos se actualizan al pulsar botones. Mantén OK para invertir el tono.
- **Atrás** sale de los ajustes y vuelve a la aplicación. Desde la aplicación regresa al menú. Dos minutos sin pulsaciones devuelven el reloj a la esfera.

El tono y el paso se guardan en el reloj. El conteo sobrevive al sueño profundo, pero se pierde al reiniciar, reprogramar o reinstalar. La migración del catálogo es de una sola vía. Las versiones anteriores pueden mostrar información desactualizada. Guarda tus archivos antes de cambiar de versión.

## Cumbre · Primera esfera .altiro

Abre **Menú → Esferas** y busca **cumbre**. Confirma con OK. Al pie del paisaje verás los pasos del día, la meta y una barra de progreso. Puedes invertir el tono desde la web de Plugins.

![Cumbre en tema claro, oscuro y vista previa](Cumbre.png)

Cumbre se instala automáticamente en la memoria de archivos. Puedes retirarla y volver a instalarla desde el teléfono. [Ver el formato](Plugins/Formato.md).

## Tarot

![Ejemplos de Tarot y personalización](Tarot.png)

Activa tarot en Ajustes → Plugins. Desde la esfera pulsa OK y busca Tarot. El icono es una carta. Abre con OK y recorre los 22 arcanos con las flechas. OK abre la lectura de la carta. Las interpretaciones son preguntas para reflexionar. Las flechas recorren tres acciones y OK confirma la elegida.

- **Fijar carta** activa la esfera Tarot con esa ilustración hasta que cambies de modo.
- **Carta diaria** activa la esfera con un ciclo de 22 días. Depende de la fecha del reloj. Reiniciar conserva la carta del día.
- **Ver dibujo** regresa a la ilustración. Atrás también vuelve al dibujo y otra pulsación sale de Tarot.

Desde Esferas puedes volver al Tarot conservando el modo anterior. [Ver los 22 dibujos](Arcanos.png). La iconografía toma como referencia el [Tarot de Marsella de Camoin y Jodorowsky](https://fr.camoin.com/tarot/Tarot-Marseille-Camoin-Jodorowsky.html). El XIII usa una hoz y espigas y el XV un macho cabrío alado.

## Actualización de los paquetes oficiales

Desde la beta 2, al arrancar, el reloj actualiza las versiones anteriores de los paquetes oficiales instalados cuando hay espacio suficiente y el sistema de archivos está verificado. Elige Ajustes → Plugins para consultar sus versiones. Los paquetes oficiales migrados muestran v2.0.0.

Las preferencias de mascota, astronomía, tarot, configuración y esfera seleccionada se mantienen en los mismos registros. Se conservan los archivos de terceros. Un plugin eliminado permanece eliminado. Si una instalación requiere más espacio, libera archivos opcionales y vuelve a arrancar. Puedes instalar manualmente los paquetes v2.0.0 desde el teléfono. Si personalizaste una Cumbre antigua y mantuviste su identificador, el reloj conserva esa copia. Para usar ambos diseños, guarda primero tu versión con otro identificador en Studio y comprueba que funciona antes de quitar la anterior.

Para modificar Cumbre, abre su archivo en Studio. El editor extrae la esfera declarativa. Exporta con otro identificador para conservar Cumbre y tu diseño. Los cuatro módulos oficiales emplean un formato de aplicación con código verificado y cuentan con su propio diseño; sus pantallas se modifican desde los archivos fuente del módulo.

## AltirOS Studio

El widget de pasos reserva cinco cifras y muestra como máximo 99999. Studio usa ese valor como ejemplo. El recuento real no cambia.

Las capas de batería, pasos, meta de pasos, progreso del día, temperatura, iluminación lunar y texto bilingüe reservan espacio a la izquierda. Coloca el borde derecho del marco donde quieras que termine el texto. Al pasar de 6230 a 10000 pasos, el valor crece hacia la izquierda. Si una etiqueta del plugin solo tiene una versión, se muestra igual en ambos idiomas.

Abre el archivo local [AltirOS.html](AltirOS.html) y pulsa **Abrir Studio**. El diseño inicial se llama **norte**. Pulsa **Nueva** si prefieres empezar con la hora centrada. Cada cuadrado del lienzo representa un píxel de los 200 × 200 del Watchy.

1. Selecciona una capa en la lista o directamente en el lienzo. Arrástrala o usa las flechas para moverla un píxel. Arrastra cualquiera de las cuatro esquinas para cambiar su tamaño, manteniendo la esquina opuesta fija. Las fuentes y los iconos respetan sus escalas disponibles. Las fotos conservan sus proporciones al arrastrar las esquinas. LCD y Panel de estado tienen tamaño fijo. X mide desde la izquierda e Y desde arriba. **Centrar** ajusta la posición horizontal.
2. En la capa Hora selecciona el formato del reloj, 24 horas o 12 horas. Para mostrar el sufijo elige **12 h con AM/PM**. Si usas LCD de 12 horas, añade **AM / PM** como capa independiente. Pixel permite cambiar la escala. Para añadir elementos, elige el tipo y pulsa **Añadir**. Los textos admiten caracteres ASCII imprimibles, sin tildes ni eñes.
3. Pulsa **Foto o imagen** y selecciona una foto local. Studio conserva sus proporciones al importarla y la coloca al fondo. Ajusta el umbral para aclararla u oscurecerla y activa el tramado para representar grises mediante puntos. Selecciona la capa de imagen y en **Forma de imagen** elige **Círculo** para recortarla. Ajusta el zoom y la posición horizontal y vertical de la foto dentro del círculo. Puedes volver a la forma rectangular o restablecer el recorte mientras editas. Una vez exportada, la imagen contiene los píxeles recortados. La conversión se realiza en tu dispositivo. La imagen monocroma queda incluida en el archivo que exportes.
4. Usa **Subir** y **Bajar** para ordenar las capas. Sobre una foto oscura puedes poner la hora en blanco. **Deshacer** recupera cambios recientes.
5. Añade los indicadores de alarma, cronómetro, temporizador y señal horaria que te interesen. Las casillas bajo el lienzo simulan sus estados. En el reloj solo aparecen los activos. La señal indica que está habilitada, incluso fuera de su horario. Los valores de ejemplo del editor no se guardan en la esfera.
6. Las esferas nuevas tienen el identificador vacío. Escribe un identificador único obligatorio, por ejemplo `mi-reloj`, y una versión como `1.0.0`. Usa **Probar en reloj virtual** y vuelve con **Abrir Studio**. Exporta antes de recargar o cerrar la pestaña. El límite es de 8192 bytes y 96 capas. Una foto a pantalla completa usa 5000 bytes de imagen.
7. Transfiere el archivo al teléfono e instálalo desde **Ajustes → WiFi → Configurar** y el gestor de plugins. Elígelo en **Menú → Esferas**. Para actualizarlo conserva el identificador y aumenta la versión.

### Crear una esfera analógica

Pulsa **Nueva analógica** para empezar con un reloj de agujas. Si ya tienes una foto o un diseño, selecciona **Reloj analógico** y pulsa **Añadir**. El reloj analógico basta para exportar la esfera. También puedes combinarlo con la hora digital.

1. Elige un diámetro de 32 a 200 píxeles. Cambiarlo conserva el centro siempre que el dial quepa en el lienzo.
2. Selecciona 4, 12 o 60 marcas y elige manecillas finas, clásicas o con contrapeso. Para colocar solo las agujas sobre una imagen, selecciona **Sin marcas** y desactiva **Borde circular**.
3. Pon el reloj analógico arriba en la lista para que las agujas pasen sobre los demás elementos. Selecciona las capas que quedan debajo desde la lista para moverlas. Usa **Dibujar en blanco** sobre fondos oscuros.
4. Cambia la hora de prueba para revisar la legibilidad. La aguja corta avanza con los minutos. El reloj actualiza la esfera una vez por minuto y al pulsar los botones.

![Esfera analógica y fases lunares](Orbita.png)

Puedes abrir [Órbita](Plugins/Orbita.altiro) con **Importar .altiro** para editar el ejemplo. Guarda tu diseño antes de cerrar la pestaña con **Exportar .altiro**.

### Configurar los elementos

Selecciona la capa para ver sus opciones. Las guías azules marcan el centro y las rosadas alinean bordes o centros con otras capas. Mantén Alt (Opción en Mac) al arrastrar para moverte libremente o desmarca **Guías y ajuste de alineación**.

| Elemento | Qué puedes configurar |
|---|---|
| Fecha | Elige el orden de día, mes y año, un año corto o una sola parte de la fecha. Puedes combinar varias capas para mostrar el día de la semana en otro tamaño. |
| Círculo | Ajusta el diámetro de 1 a 200 píxeles y elige contorno o relleno. |
| Fase lunar | Elige hemisferio y escala de 1× a 12×. Cada nivel añade 16 píxeles de diámetro. Desde 3× se ven cráteres y mares. |
| Progreso Luna | Muestra el porcentaje iluminado. Aumenta hasta la luna llena y disminuye hasta la nueva. |
| Barra de progreso | Elige pasos respecto de la meta, batería, hora, día, semana, mes, año o iluminación lunar. La semana empieza el lunes. Ajusta ancho y alto. |
| Pasos de hoy y Meta diaria de pasos | El primero muestra lo que llevas recorrido en pasos y el segundo, el objetivo elegido en Ajustes. |
| Icono | Elige entre 14 símbolos. La batería refleja la carga. Los demás sirven como etiquetas gráficas. |

**Minutos hasta medianoche**, **Día transcurrido** y **Panel de estado** pueden usarse juntos. El editor ajusta las escalas que ofrece según el espacio que ocuparía el dato más largo. Si superas el límite de dibujo, reduce el tamaño de las capas grandes que se superponen.

Para probar el diseño, usa **Fecha de prueba**, **Hora de prueba** y los botones de avance de día. Comprueba el cambio de AM a PM a mediodía y el inicio del año al pasar del 31 de diciembre al 1 de enero. La vista previa usa valores de ejemplo para pasos, temperatura y batería.

**Importar .altiro** abre esferas independientes V1 y extrae una esfera de paquetes V3. Studio guarda una esfera independiente. Al extraerla de un paquete, dale un identificador nuevo para instalarla junto al original. Una imagen reimportada ya está convertida en blanco y negro. Para cambiar el tramado vuelve a cargar la foto original.

## Brisa y Ritmo

Instala [brisa.altiro](SDK/brisa.altiro) desde el gestor del teléfono. Elige **Menú → Esferas → brisa** para consultar la hora, la fecha, la batería y el avance de tu meta de pasos. Abre **ritmo** en el menú y pulsa Abajo para pasar de la meta diaria al porcentaje del día transcurrido. Pulsa Atrás para salir. En **Ajustes → Plugins**, la entrada **brisa** controla ambas funciones.

La [guía del SDK](SDK/README.md) incluye la plantilla editable.

## Textos bilingües en Studio

Añade una capa **Texto libre**. En **Texto base / inglés** escribe `STEPS` y en **Texto en español (opcional)** escribe `PASOS`. Cambia de idioma en Studio para previsualizar cada versión. Se reserva espacio para la más larga. Cada variante admite de 1 a 33 caracteres ASCII imprimibles, sin ñ ni tildes. Si solo completas el primer campo, se muestra el mismo texto en ambos idiomas.

Descarga [Brisa 1.1.0](SDK/brisa.altiro) para probar una esfera y una aplicación compatibles. Instala el paquete una vez. Cambia el idioma y comprueba los textos de **brisa** en Esferas y **ritmo** en el menú. Las versiones anteriores del firmware necesitan actualizarse antes de instalar paquetes bilingües.

![Astronomía sin conexión](Astro.png)

Los ejemplos Dúo, Estado, Horizonte, Medianoche y Pulso pasan a las pruebas internas. Esta actualización conserva las copias instaladas en el reloj.

## Astro · Sol y Luna sin conexión

La casilla derecha de la segunda fila del menú se llama Astro. Conserva los accesos que antes abrían Luna. La esfera Lunar sigue disponible en Esferas.

Usa Arriba y Abajo para cambiar de vista. OK avanza la fecha de consulta un día y conserva la vista. Después de siete días, otro OK vuelve a hoy. Atrás sale. Al abrir Astro de nuevo siempre empiezas en la fecha actual. La consulta mantiene intactos el reloj, las alarmas y la edad de tus mascotas. Tras dos minutos sin tocar botones vuelves a la esfera.

1. **Luna** muestra el disco con el sur arriba, la fase, el porcentaje iluminado y los días completos desde la última luna nueva. La fecha futura usa la misma hora local.
2. **Sol** muestra salida, puesta y duración del día. La barra gruesa marca los periodos sobre el horizonte entre medianoche y medianoche.
3. **Crepúsculo** muestra los límites de la luz civil, náutica y astronómica. Cada fila indica cuándo el centro solar cruza los 6°, 12° o 18° bajo el horizonte, por la mañana y por la tarde.
4. **Luna local** muestra salida, puesta y tiempo sobre el horizonte. La puesta puede ocurrir antes de la salida del mismo día. En ese caso la barra queda dividida en dos.
5. **Fases** muestra las próximas cuatro fases principales desde la hora consultada. «Crec.» y «Meng.» corresponden a los cuartos creciente y menguante.

Los horarios se muestran en formato de 24 horas. «--:--» indica que no se encontró ese cruce en la fecha consultada. El cálculo usa un horizonte ideal y aproximaciones orbitales. Las montañas y las condiciones atmosféricas pueden cambiar lo que ves. Los cruces muy breves en latitudes extremas pueden pasar inadvertidos.

**Ubicación.** Sin ciudad, Astro sigue mostrando la Luna y las próximas fases. Para calcular el Sol, los crepúsculos y la Luna local, configura una ciudad. Astro usa la ubicación guardada sin encender la radio y aplica el mismo desfase UTC a todas las fechas consultadas. Vuelve a sincronizar cuando cambie el horario de verano.

En AltirOS.html abre Pruebas → Ciudad para Clima y Astro. Escribe una de las 26 sugerencias y pulsa Usar ciudad. El simulador usa el desfase del navegador y datos meteorológicos de ejemplo. La imagen Astro.png ilustra una prueba con Villarrica.

**Comprobación.** Se compararon las tres fases del 17, 24 y 30 de diciembre de 2026 en UTC con las [tablas del USNO](https://aa.usno.navy.mil/calculated/moon/phases?year=2026). Las diferencias fueron de aproximadamente 2, 8 y 6 minutos. Son tres ejemplos, sin garantía de precisión para otras fechas.

## Diagnóstico y prueba de autonomía

Mantén OK para abrir Ajustes. Desde la primera fila pulsa Arriba dos veces y confirma Sistema. Con los atajos de fábrica también puedes pulsar Atrás desde la esfera. Las flechas recorren seis páginas. Atrás sale.

| Página | Qué indica |
|---|---|
| 1 · Diagnóstico | Reloj interno, acelerómetro, RAM libre en ese momento y tamaño del programa |
| 2 · RAM libre | Mínimos de memoria dinámica interna libre registrados al usar el portal, hacer solicitudes HTTPS y dibujar |
| 3 · Flash | Programa, margen de la partición Huge APP y capacidad asignada a SPIFFS. Los 896 KiB son capacidad asignada, no espacio libre medido |
| 4 · Autonomía | Duración de una prueba manual y lecturas inicial y final de batería |
| 5 · Recuperación | Modo seguro, plugins, limpieza y restauración |
| 6 · Archivos | Estado de SPIFFS, capacidad útil y margen prudente |

**Primera comprobación.** El instalador prepara automáticamente una partición correcta que esté completamente vacía. En una memoria ya verificada añade los paquetes pendientes sin reemplazar los existentes. Si faltan paquetes, entra en Ajustes → Sistema, pulsa Arriba y revisa Archivos. Si indica Disponible o Sin inicializar, pulsa OK para preparar y volver a intentar. No borres la flash. Si eliminaste voluntariamente un paquete, el reinicio respeta tu elección.
- **Verificado** indica que se leyó la marca de prueba. Al crearla se vuelve a montar SPIFFS antes de comprobarla. OK revisa la marca sin reescribirla.
- **Recuperado** indica que se completó una marca pendiente válida. La siguiente revisión debería indicar «Verificado».
- **Protegido**, **Otra partición** o **Error de E/S** indican que conviene detener la prueba. Conserva una foto del mensaje y mantén desactivado el borrado de flash. Las funciones integradas siguen disponibles.
- **Poco espacio** indica que el margen estimado es inferior a 8 KiB para una prueba nueva.

El margen prudente se calcula restando lo ocupado al 75 % de la capacidad útil que comunica SPIFFS, con un mínimo de cero. Los valores de la imagen son ficticios. En el simulador puedes cambiar el estado en Pruebas → Archivos simulados.


![Ejemplo generado con datos simulados](Sistema-ejemplo.png)

**RAM libre.** Esta página muestra la memoria mínima disponible durante el dibujo, el uso del panel web y la sincronización. Dos guiones indican que aún falta una medición para esa actividad.

**Autonomía.** Carga el reloj y desconecta el USB. Deja estabilizar el voltaje unos minutos. Desde la primera página de Sistema pulsa Abajo tres veces y luego OK para iniciar. Sal con Atrás y usa el reloj como de costumbre. Tras 24 horas o el intervalo que quieras comparar, vuelve a la cuarta página y pulsa OK para terminar antes de conectar el cargador. Guarda una foto del resultado y anota la esfera, el intervalo de refresco, la actividad y las sincronizaciones.

El resultado mide un intervalo real, sin extrapolar la duración de una carga completa. El porcentaje procede del voltaje y puede fluctuar. «Posible recarga» indica un aumento de al menos 150 mV sobre el mínimo observado. Si aparece, repite la prueba para obtener una referencia limpia. La prueba en curso sobrevive al sueño profundo, pero se pierde al reiniciar o reprogramar. Se conserva la última prueba terminada que se haya guardado correctamente. OK inicia otra cuando no hay una activa.

En el simulador, usa Pruebas para cambiar el porcentaje y avanzar la hora. Los valores simulados no miden el consumo del ESP32.

## Recuperación

Mantén **OK** para entrar en Ajustes. Desde Formato pulsa Arriba dos veces y confirma Sistema. Desde Diagnóstico pulsa dos veces Arriba y confirma Recuperación. Usa las flechas para elegir una acción y pulsa OK. Cada confirmación empieza en **Cancelar**. Pulsa Abajo y OK solo si quieres continuar.

![Recuperación, confirmaciones y modo seguro en pantallas simuladas](Recuperacion.png)

| Opción | Qué cambia |
|---|---|
| Modo seguro | Muestra la hora y pausa los plugins hasta salir del modo seguro o reiniciar normalmente. Mantiene los archivos y su selección. |
| Desactivar todo | Desactiva todas las aplicaciones y esferas externas. Los archivos quedan disponibles para reactivarlos uno a uno. |
| Recuperar cinco | Reinstala los paquetes de fábrica ausentes cuando el firmware incluye el instalador. Respeta los que ya existen. Revisa la esfera activa si recuperaste Cumbre. |
| Limpiar restos | Cuenta los archivos de instalación sin referencia. Confirma para eliminar únicamente esos restos. |
| Ajustes iniciales | Restablece esfera, diseño, atajos, vibración, formato y preferencias de actividad. Conserva WiFi, alarmas, mascotas, historial y paquetes. |
| Restablecer de fábrica | Borra WiFi, ubicación, clima, mascotas, alarmas, historial, ajustes y plugins del usuario. El reloj se reinicia y en la edición estándar recupera Cumbre activa y los otros cuatro paquetes desactivados. |

**Si el reloj falla al iniciar**, mantén los dos botones izquierdos, Atrás y OK, durante el arranque. Tras tres reinicios consecutivos por fallo de programa o temporizador de vigilancia, el reloj intenta entrar automáticamente en modo seguro. Una desconexión de batería puede reiniciar ese recuento.

Para aislar el fallo, abre Ajustes → Plugins y desactiva el paquete sospechoso. Vuelve a Recuperación y selecciona Salir del modo seguro. Si aparece «Índice dañado», el reloj bloquea los cambios en los paquetes. Evita borrar la memoria y conserva el mensaje para diagnóstico.

«Sin copia del índice» indica que falta la copia de respaldo. Reinicia y revisa Recuperación antes de modificar plugins. Si el navegador dice «El catálogo cambió», recarga Plugins y comprueba el nombre y la versión antes de repetir la acción.

**Antes de restablecer de fábrica**, guarda los archivos que quieras reinstalar. Se requieren dos confirmaciones independientes. En la última, la opción **Borrar mis datos** es irreversible. Si compilaste la edición ligera sin instalador, vuelve a cargar la edición estándar para recuperar los paquetes de fábrica. El simulador solo modifica su propio estado.

## Simulador y reloj

El simulador funciona en el navegador de forma independiente. El catálogo inicial incluye cinco paquetes y se restablece al recargar. El simulador reproduce las funciones con JavaScript y estima el espacio. La pestaña Pruebas del navegador permite simular datos y avanzar el tiempo. Es independiente de Ajustes → Pruebas del reloj. El firmware no incluye todavía Bluetooth. El portal web temporal configura la red, la ubicación y la personalización. La hora, la batería y los datos del diagnóstico del simulador no proceden del Watchy.
