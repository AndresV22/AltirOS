#pragma once
#include <stdint.h>
#include <stddef.h>
namespace manager092 {
struct Slot {char id[16]; uint8_t version[3],bank,invert; uint16_t size;};
struct Catalog {Slot slots[8]; uint8_t active;};
extern Catalog catalog;
void load();
bool disable();
uint8_t *read(int i);
const char *command(uint8_t *data,size_t size);
}
