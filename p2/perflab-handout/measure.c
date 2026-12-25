#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "defs.h"

void naive_rotate(int dim, pixel *src, pixel *dst);

/* kernels.c normally gets these callbacks from driver.c.  A standalone
 * cachegrind run does not need the driver, so provide empty callbacks here. */
void add_rotate_function(lab_test_func function, char *description)
{
    (void)function;
    (void)description;
}

void add_smooth_function(lab_test_func function, char *description)
{
    (void)function;
    (void)description;
}

static int parse_dimension(const char *text)
{
    char *end = NULL;
    long value = strtol(text, &end, 10);
    if (text[0] == '\0' || end == text || *end != '\0' || value <= 0 || value > INT_MAX)
        return 0;
    return (int)value;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s DIM\n", argv[0]);
        return 2;
    }

    int dim = parse_dimension(argv[1]);
    if (dim == 0 || (size_t)dim > SIZE_MAX / (size_t)dim / sizeof(pixel)) {
        fprintf(stderr, "invalid dimension: %s\n", argv[1]);
        return 2;
    }

    size_t count = (size_t)dim * (size_t)dim;
    pixel *src = calloc(count, sizeof(*src));
    pixel *dst = calloc(count, sizeof(*dst));
    if (src == NULL || dst == NULL) {
        fprintf(stderr, "allocation failed for %d x %d: %s\n", dim, dim, strerror(errno));
        free(src);
        free(dst);
        return 1;
    }

    for (size_t i = 0; i < count; ++i) {
        src[i].red = (unsigned short)(i & 0xffffu);
        src[i].green = (unsigned short)((i * 3u) & 0xffffu);
        src[i].blue = (unsigned short)((i * 7u) & 0xffffu);
    }

    naive_rotate(dim, src, dst);

    volatile unsigned long checksum = 0;
    for (size_t i = 0; i < count; ++i)
        checksum += dst[i].red + dst[i].green + dst[i].blue;
    fprintf(stderr, "dim=%d checksum=%lu\n", dim, checksum);

    free(src);
    free(dst);
    return 0;
}
