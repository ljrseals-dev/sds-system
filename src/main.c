#include <stdio.h>
#include <string.h>
#include "sds.h"

int main(void) {
    printf("--- Building SDS from Scratch ---\n\n");

    /* 1. Create a string */
    sds my_string = sdsnew("redis");
    printf("Original: %s\n", my_string);
    printf("Length (O(1) lookup): %zu\n", sdslen(my_string));
    printf("Available space: %zu\n\n", sdsavail(my_string));

    /* 2. Standard C compatibility */
    printf("Standard printf works: %s\n\n", my_string);

    /* 3. Append (tests dynamic resizing) */
    printf("Appending ' is awesome'...\n");
    my_string = sdscat(my_string, " is awesome");

    printf("New string: %s\n", my_string);
    printf("New Length (O(1) lookup): %zu\n", sdslen(my_string));
    printf("Available space (allocated): %zu\n\n", sdsavail(my_string));

    /* 4. Binary safety */
    printf("Testing binary safety (inserting a null byte)...\n");
    sds bin_string = sdsnewlen("abc\0def", 7);

    printf("Standard strlen(): %zu\n", strlen(bin_string));
    printf("SDS sdslen():      %zu\n", sdslen(bin_string));

    /* Clean up */
    sdsfree(my_string);
    sdsfree(bin_string);

    return 0;
}
