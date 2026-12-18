# AltirOS 0.9.10-alpha.3 para Watchy v2.0

[English](LEEME.md) | **Español**

**Versión experimental.** En el reloj físico, instala el firmware antes de probar [Vasos](../SDK/vasos.altiro). Vasos 1.1.0 incluye la esfera hidratacion. Cambia la meta diaria en Ajustes → Plugins → vasos-berry → Ajustes. Abre AltirOS.html y elige **Crear aplicación → Vasos** para probar el ejemplo sin conexión.

Esta carpeta contiene el programa del reloj. Para instalarlo por primera vez, sigue la [guía de instalación de Arduino IDE y sus bibliotecas](../README.es.md#instalación-en-el-reloj). La carga sustituye el programa que hay en el reloj.

## Idioma al iniciar

El reloj arranca en inglés si no tiene una preferencia guardada. Mantén OK en la esfera, pulsa ↑ desde la primera fila de **Settings** y pulsa OK en **Language**. Para seguir esta guía, elige **Español** también en AltirOS.html. El panel WiFi del teléfono usa el idioma del reloj.

## Configuración de Arduino IDE

Abre [AltirOS.ino](AltirOS.ino) con la carpeta `src` a su lado. El paquete de placas utilizado es **esp32 by Espressif Systems 4.0.0**.

| Opción en Herramientas | Valor |
|---|---|
| Board | Watchy |
| Board Revision | Watchy v2.0 |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| Upload Speed | 115200 |
| Erase All Flash Before Sketch Upload | Disabled |
| Port | El que aparece al conectar el reloj con un cable USB de datos |

Pulsa **Verificar** y después **Subir**. Mantén el reloj conectado hasta que termine la carga. Si actualizas una instalación de AltirOS con las mismas particiones, dejar el borrado completo desactivado permite conservar los ajustes y los plugins.

## Al encender el reloj

En esta versión, **Ajustes → Plugins** permite activar varias esferas. En **Menú → Esferas**, recórrelas con las flechas y confirma con **OK**. Puedes probar el paquete opcional [Brisa](../SDK/brisa.altiro) desde el [gestor del teléfono](../Manual.es.md#gestionar-plugins-desde-el-reloj).

En una instalación nueva, Cumbre es la esfera inicial. Mantén **OK** para abrir Ajustes. En **Plugins** puedes activar Mascota, Astro, Tarot y 18 SEP. Si el reloj se reinicia repetidamente, mantén pulsados los dos botones de la izquierda al arrancar para entrar en modo seguro.

[Manual de usuario](../Manual.es.md) · [Recuperación](../Manual.es.md#recuperación) · [Cambios por versión](../CHANGELOG.es.md)

El [SDK opcional](../SDK/README.md) permite crear plugins en el ordenador. Para probar el ejemplo, instala [Brisa](../SDK/brisa.altiro) desde el teléfono.

Para crear una esfera con una foto, abre AltirOS.html y pulsa **Abrir Studio**. Los cuatro indicadores independientes requieren el firmware beta 1 o posterior. [Manual de Studio](../Manual.es.md#altiros-studio).

Para usar Órbita, Selene y las nuevas capas de Studio, comprueba que Ajustes → Sistema indique 0.9.10-alpha.3. Abre [el manual de Studio](../Manual.es.md#altiros-studio) para configurar las capas.

La 0.9.10-alpha.3 conserva los paquetes y ajustes anteriores. Abre el panel en el navegador completo del teléfono desde http://192.168.4.1/ para guardar cambios.

Desde la beta 2, el reloj migra los paquetes oficiales instalados a v2.0.0 si hay espacio temporal. Comprueba las versiones en Ajustes → Plugins. Conserva Huge APP y mantén el borrado completo desactivado. Si ya eliminaste un paquete, la migración no lo reinstala.

[Portal local](http://192.168.4.1/) · [Documentación técnica](../Documentacion-tecnica.es.md)
