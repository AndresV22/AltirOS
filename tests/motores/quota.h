#pragma once
#include <stddef.h>
void *quota_alloc(size_t n);
void *quota_realloc(void *ptr,size_t n);
void quota_free(void *ptr);
extern size_t used96,peak96;
extern int denied96;
