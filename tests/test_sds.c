#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "sds.h"

static void test_creation(void) {
    sds s = sdsnew("hello");
    assert(s != NULL);
    assert(sdslen(s) == 5);
    assert(strcmp(s, "hello") == 0);
    assert(sdsavail(s) == 0);
    sdsfree(s);
    printf("  [PASS] creation\n");
}

static void test_empty(void) {
    sds s = sdsnew(NULL);
    assert(s != NULL);
    assert(sdslen(s) == 0);
    assert(s[0] == '\0');
    sdsfree(s);

    s = sdsnewlen("", 0);
    assert(s != NULL);
    assert(sdslen(s) == 0);
    sdsfree(s);
    printf("  [PASS] empty string\n");
}

static void test_binary_safety(void) {
    sds s = sdsnewlen("a\0b", 3);
    assert(s != NULL);
    assert(sdslen(s) == 3);
    assert(strlen(s) == 1); /* standard C stops at null */
    assert(s[0] == 'a' && s[1] == '\0' && s[2] == 'b');
    sdsfree(s);
    printf("  [PASS] binary safety\n");
}

static void test_append(void) {
    sds s = sdsnew("foo");
    assert(s != NULL);

    s = sdscat(s, "bar");
    assert(s != NULL);
    assert(sdslen(s) == 6);
    assert(strcmp(s, "foobar") == 0);

    s = sdscatlen(s, "!", 1);
    assert(s != NULL);
    assert(sdslen(s) == 7);
    assert(strcmp(s, "foobar!") == 0);

    sdsfree(s);
    printf("  [PASS] append\n");
}

static void test_preallocation(void) {
    sds s = sdsnew("hi");
    assert(s != NULL);
    assert(sdsavail(s) == 0);

    s = sdscat(s, " there");
    assert(s != NULL);
    /* After growth we should have some free space left */
    assert(sdslen(s) == 8);
    assert(sdsavail(s) > 0);

    sdsfree(s);
    printf("  [PASS] preallocation\n");
}

int main(void) {
    printf("Running SDS test suite...\n");
    test_creation();
    test_empty();
    test_binary_safety();
    test_append();
    test_preallocation();
    printf("All tests passed.\n");
    return 0;
}
