#include "sds.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static void *default_malloc(void *ctx,size_t n){(void)ctx;return malloc(n);}
static void *default_realloc(void *ctx,void*p,size_t n){(void)ctx;return realloc(p,n);}
static void default_free(void *ctx,void*p){(void)ctx;free(p);}
static const sds_allocator default_allocator={default_malloc,default_realloc,default_free,NULL};
static int allocator_valid(const sds_allocator*a){return a&&a->malloc_fn&&a->realloc_fn&&a->free_fn;}
sds sdsnewlen_with_allocator(const void*init,size_t n,const sds_allocator*a){
 struct sdshdr8*sh;const size_t h=offsetof(struct sdshdr8,buf);
 if(n>UINT8_MAX||n>SIZE_MAX-h-1U||!allocator_valid(a))return NULL;
 sh=a->malloc_fn(a->context,h+n+1U);if(!sh)return NULL;
 sh->len=(uint8_t)n;sh->alloc=(uint8_t)n;sh->flags=0;sh->allocator=*a;
 if(init&&n)memcpy(sh->buf,init,n);else if(n)memset(sh->buf,0,n);
 sh->buf[n]='\0';return sh->buf;
}
sds sdsnewlen(const void*p,size_t n){return sdsnewlen_with_allocator(p,n,&default_allocator);}
sds sdsnew(const char*p){return p?sdsnewlen(p,strlen(p)):sdsnewlen(NULL,0U);}
void sdsfree(sds s){struct sdshdr8*sh;sds_allocator a;if(!s)return;sh=SDS_HDR(s);a=sh->allocator;a.free_fn(a.context,sh);}
size_t sdslen(const sds s){return s?(size_t)SDS_HDR(s)->len:0U;}
size_t sdsavail(const sds s){struct sdshdr8*sh;if(!s)return 0U;sh=SDS_HDR(s);return(size_t)sh->alloc-(size_t)sh->len;}
sds sdsMakeRoomFor(sds s,size_t n){
 struct sdshdr8*sh,*grown;size_t need,cap;const size_t h=offsetof(struct sdshdr8,buf);
 if(!s)return NULL;sh=SDS_HDR(s);if(n<=(size_t)sh->alloc-(size_t)sh->len)return s;
 if(n>(size_t)UINT8_MAX-(size_t)sh->len)return NULL;
 need=(size_t)sh->len+n;cap=sh->alloc?(size_t)sh->alloc*2U:1U;
 if(cap<need)cap=need;if(cap>UINT8_MAX)cap=UINT8_MAX;
 grown=sh->allocator.realloc_fn(sh->allocator.context,sh,h+cap+1U);
 if(!grown)return NULL;grown->alloc=(uint8_t)cap;return grown->buf;
}
static int overlaps(const sds s,const void*p,size_t n){
 uintptr_t b,e,ab,ae;size_t total;if(!p||!n)return 0;b=(uintptr_t)p;
 if(n>UINTPTR_MAX-b)return 1;e=b+n;ab=(uintptr_t)SDS_HDR(s);
 total=offsetof(struct sdshdr8,buf)+(size_t)SDS_HDR(s)->alloc+1U;
 if(total>UINTPTR_MAX-ab)return 1;ae=ab+total;return b<ae&&ab<e;
}
sds sdscatlen(sds s,const void*t,size_t n){
 struct sdshdr8*sh;size_t old;void*copy=NULL;const void*src=t;sds out;
 if(!s||(t==NULL&&n!=0U))return NULL;if(n==0U)return s;
 sh=SDS_HDR(s);old=sh->len;
 if(n>(size_t)UINT8_MAX-old)return NULL;
 if(overlaps(s,t,n)){copy=sh->allocator.malloc_fn(sh->allocator.context,n);if(!copy)return NULL;memcpy(copy,t,n);src=copy;}
 out=sdsMakeRoomFor(s,n);
 if(!out){if(copy)sh->allocator.free_fn(sh->allocator.context,copy);return NULL;}
 sh=SDS_HDR(out);memmove(out+old,src,n);sh->len=(uint8_t)(old+n);out[sh->len]='\0';
 if(copy)sh->allocator.free_fn(sh->allocator.context,copy);return out;
}
sds sdscat(sds s,const char*t){if(!s||!t)return NULL;return sdscatlen(s,t,strlen(t));}
