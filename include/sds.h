#ifndef SDS_H
#define SDS_H

#include <stdint.h>
#include <stddef.h>

/*
 * SDS Header (sdshdr8 layout)
 * Packed so the flexible array member 'buf' sits immediately after 'flags'.
 */
struct __attribute__((__packed__)) sdshdr8 {
    uint8_t len;         /* used length */
    uint8_t alloc;       /* allocated memory (excluding header and null term) */
    unsigned char flags; /* type of header (0 for sdshdr8) */
    char buf[];          /* the actual string data (flexible array) */
};

typedef char *sds;

/* Given the sds pointer (points to 'buf'), step back to the header. */
#define SDS_HDR(s) ((struct sdshdr8 *)((s) - sizeof(struct sdshdr8)))

/* Core API */
sds sdsnewlen(const void *init, size_t initlen);
sds sdsnew(const char *init);
void sdsfree(sds s);
size_t sdslen(const sds s);
size_t sdsavail(const sds s);
sds sdsMakeRoomFor(sds s, size_t addlen);
sds sdscatlen(sds s, const void *t, size_t len);
sds sdscat(sds s, const char *t);

#endif /* SDS_H */
