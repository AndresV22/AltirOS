# Mantenimiento de AltirOS

En cada versión, antes de publicarla o entregarla al usuario:

- Revisar README.md para una persona sin experiencia en programación. Comprobar versión, requisitos, instalación, botones, imágenes y enlaces relativos al manual y la documentación técnica.
- Añadir una entrada a CHANGELOG.md con la versión, cambios reales, compatibilidad, pasos de actualización y límites de las pruebas. Conservar las entradas anteriores. Separar planes de funciones disponibles.
- Revisar Manual.md, AltirOS/LEEME.md, Documentacion-tecnica.md y la hoja de ruta. Comprobar la versión del firmware y del simulador.
- Compilar para Watchy v2.0 con Huge APP. Distinguir pruebas locales de las realizadas en hardware.

## Idioma del código

Escribir los comentarios en inglés, incluidos los docstrings y los comentarios generados. Mantenerlos breves y precisos. Conservar los avisos y licencias originales de terceros.

## Bilingual documentation

Keep English as the default and Spanish in matching .es.md files for README, Manual, AltirOS/LEEME, Documentacion-tecnica, AltirOS-Hoja-de-ruta-y-plugins and CHANGELOG. Update both languages together in every release. Translate every section in full, including examples, links, images, warnings, limits and historical details. Preserve reciprocal language links. Run `python3 tests/docs_parity.py` and review meaning and terminology manually. Structural checks alone cannot establish translation accuracy.

## Branch workflow

- Start each version on feature/<version> from develop. Merge into develop only after Andrés approves the version.
- Use bugfix/<name> for fixes to changes already merged into develop. Use hotfix/<name> for urgent release fixes.
- The first merge from develop into release is planned for 1.0.0 after validation.

## Simulator

Edit simulator/ sources. Run `python3 simulator/build.py` to regenerate AltirOS.html for offline use and `python3 simulator/build.py --check` to verify it. The API examples and translations come from SDK/vasos.be and i18n/.
