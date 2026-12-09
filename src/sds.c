#include <stdlib.h>
#include <string.h>
#include "sds.h"

sds sdsnewlen(const void *init, size_t initlen) {
    struct sdshdr8 *sh;

    /* header + string + null terminator */
    sh = malloc(sizeof(struct sdshdr8) + initlen + 1);
    if (sh == NULL) return NULL;

    sh->len = (uint8_t)initlen;
    sh->alloc = (uint8_t)initlen;
    sh->flags = 0; /* sdshdr8 */

    if (init && initlen) {
        memcpy(sh->buf, init, initlen);
    }
    sh->buf[initlen] = '\0';

    /* Return pointer to the buffer, not the header */
    return sh->buf;
}

sds sdsnew(const char *init) {
    size_t initlen = (init == NULL) ? 0 : strlen(init);
    return sdsnewlen(init, initlen);
}

void sdsfree(sds s) {
    if (s == NULL) return;
    free(SDS_HDR(s));
}

size_t sdslen(const sds s) {
    return SDS_HDR(s)->len;
}

size_t sdsavail(const sds s) {
    struct sdshdr8 *sh = SDS_HDR(s);
    return sh->alloc - sh->len;
}

sds sdsMakeRoomFor(sds s, size_t addlen) {
    struct sdshdr8 *sh = SDS_HDR(s);
    size_t avail = sdsavail(s);
    if (avail >= addlen) return s; /* already enough space */

    size_t len = sh->len;
    size_t newlen = len + addlen;

    /*
     * Simplified growth for the uint8_t demo:
     * double while under the 255 limit, otherwise allocate exactly what is needed.
     * (A real Redis SDS would promote to sdshdr16 / sdshdr32 / sdshdr64.)
     */
    if (newlen < 255) {
        newlen *= 2;
        if (newlen > 255) newlen = 255;
    } else {
        newlen = len + addlen;
        if (newlen > 255) {
            /* Cannot grow further with sdshdr8; fail for this demo */
            return NULL;
        }
    }

    struct sdshdr8 *new_sh = realloc(sh, sizeof(struct sdshdr8) + newlen + 1);
    if (new_sh == NULL) return NULL;

    new_sh->alloc = (uint8_t)newlen;
    return new_sh->buf;
}

sds sdscatlen(sds s, const void *t, size_t len) {
    size_t curlen = sdslen(s);

    s = sdsMakeRoomFor(s, len);
    if (s == NULL) return NULL;

    struct sdshdr8 *sh = SDS_HDR(s);
    memcpy(s + curlen, t, len);

    sh->len = (uint8_t)(curlen + len);
    s[sh->len] = '\0';

    return s;
}

sds sdscat(sds s, const char *t) {
    return sdscatlen(s, t, strlen(t));
}
