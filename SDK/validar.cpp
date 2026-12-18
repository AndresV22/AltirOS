// Ejecuta en el ordenador las reglas de aceptación del firmware para V1 y V3.
#include "../AltirOS/src/Package98.h"
#include <cstdio>

int main() {
    static uint8_t bytes[65536];
    size_t size = fread(bytes, 1, sizeof bytes, stdin);
    if (ferror(stdin) || size < 44 || size == sizeof bytes) return 1;
    bool valid = bytes[4] == 3 ? package98::valid(bytes, size) : plugin091::valid(bytes, size);
    return valid ? 0 : 1;
}
