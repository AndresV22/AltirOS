// Contabilidad de Berry para una única VM. Incluye nuestra cabecera por bloque.
#include "quota.h"
#include <stdlib.h>
typedef union { size_t n; max_align_t alignment; } Header;
size_t used96,peak96;
int denied96;
void quota_free(void *ptr){
 if(ptr){Header *h=(Header*)ptr-1;used96-=h->n;free(h);}
}
void *quota_realloc(void *ptr,size_t n){
 if(!n){quota_free(ptr);return NULL;}
 Header *old=ptr?(Header*)ptr-1:NULL;
 size_t other=used96-(old?old->n:0);
 if(other+sizeof(Header)>32768 || n>32768-other-sizeof(Header)){denied96++;return NULL;}
 Header *h=realloc(old,n+sizeof(Header));
 if(!h)return NULL;
 h->n=n+sizeof(Header);used96=other+h->n;
 if(used96>peak96)peak96=used96;
 return h+1;
}
void *quota_alloc(size_t n){return quota_realloc(NULL,n);}
