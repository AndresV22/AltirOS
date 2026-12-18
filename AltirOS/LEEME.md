# AltirOS 0.9.8-alpha.3 para Watchy v2.0

Esta carpeta contiene el programa del reloj. Para instalarlo por primera vez, sigue la [guía de instalación de Arduino IDE y sus bibliotecas](../README.md#instalación-en-el-reloj). La carga sustituye el programa que hay en el reloj.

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

En esta versión, **Ajustes → Plugins** permite activar varias esferas. En **Menú → Esferas**, recórrelas con las flechas y confirma con **OK**. Puedes probar el paquete opcional [Dúo](../Plugins/Duo.altiro) desde el [gestor del teléfono](../Manual.md#gestionar-plugins-desde-el-reloj).

En una instalación nueva, Cumbre es la esfera inicial. Mantén **OK** para abrir Ajustes. En **Plugins** puedes activar Mascota, Astro, Tarot y 18 SEP. Si el reloj se reinicia repetidamente, mantén pulsados los dos botones de la izquierda al arrancar para entrar en modo seguro.

[Manual de usuario](../Manual.md) · [Recuperación](../Manual.md#recuperación) · [Cambios por versión](../CHANGELOG.md)

El [SDK opcional](../SDK/README.md) permite crear plugins en el ordenador. Para probar el ejemplo, instala [Brisa](../SDK/brisa.altiro) desde el teléfono.
