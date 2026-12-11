#include "sds.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x);return 1;}}while(0)
typedef struct state{int fail_next;size_t frees;}state;
static void*tm(void*p,size_t n){state*s=p;if(s->fail_next){s->fail_next=0;return NULL;}return malloc(n);}
static void*tr(void*p,void*q,size_t n){state*s=p;if(s->fail_next){s->fail_next=0;return NULL;}return realloc(q,n);}
static void tf(void*p,void*q){state*s=p;s->frees++;free(q);}
static int basics(void){sds s=sdsnew("hello");CHECK(s&&sdslen(s)==5U&&strcmp(s,"hello")==0);sdsfree(s);s=sdsnew(NULL);CHECK(s&&sdslen(s)==0U&&s[0]=='\0');sdsfree(s);CHECK(sdslen(NULL)==0U&&sdsavail(NULL)==0U&&sdsMakeRoomFor(NULL,1U)==NULL);CHECK(sdscat(NULL,"x")==NULL&&sdsnewlen("x",256U)==NULL&&sdsnewlen("x",SIZE_MAX)==NULL);return 0;}
static int boundaries(void){const size_t lens[]={0U,1U,254U,255U};char b[255];size_t i;memset(b,'b',sizeof(b));for(i=0;i<4U;i++){sds s=sdsnewlen(b,lens[i]);CHECK(s&&sdslen(s)==lens[i]&&s[lens[i]]=='\0');sdsfree(s);}return 0;}
static int binary_growth(void){const unsigned char raw[]={'a',0,'b'};char x[40];sds s=sdsnewlen(raw,sizeof(raw));CHECK(s&&sdslen(s)==3U&&s[1]=='\0'&&s[2]=='b');memset(x,'z',sizeof(x));{sds n=sdscatlen(s,x,sizeof(x));CHECK(n);s=n;}CHECK(sdslen(s)==43U&&s[43]=='\0');sdsfree(s);return 0;}
static int aliasing(void){sds s=sdsnew("abc");CHECK(s);{sds n=sdscatlen(s,s,3U);CHECK(n);s=n;}CHECK(sdslen(s)==6U&&memcmp(s,"abcabc",6U)==0);{sds n=sdscatlen(s,s+1,3U);CHECK(n);s=n;}CHECK(sdslen(s)==9U&&memcmp(s,"abcabcbca",9U)==0);sdsfree(s);return 0;}
static int allocator_failure(void){state st={0,0U};sds_allocator a={tm,tr,tf,&st};sds s=sdsnewlen_with_allocator("abc",3U,&a);CHECK(s);st.fail_next=1;CHECK(sdscatlen(s,s,3U)==NULL);CHECK(sdslen(s)==3U&&memcmp(s,"abc",3U)==0);st.fail_next=1;CHECK(sdsMakeRoomFor(s,20U)==NULL);CHECK(sdslen(s)==3U);{sds n=sdscat(s,"def");CHECK(n);s=n;}CHECK(sdslen(s)==6U&&memcmp(s,"abcdef",6U)==0);sdsfree(s);CHECK(st.frees==1U);return 0;}
int main(void){int n=0;puts("Running SDS 0.2 tests...");n+=basics();n+=boundaries();n+=binary_growth();n+=aliasing();n+=allocator_failure();if(n){fprintf(stderr,"%d test group(s) failed\n",n);return EXIT_FAILURE;}puts("All SDS 0.2 test groups passed.");return EXIT_SUCCESS;}
