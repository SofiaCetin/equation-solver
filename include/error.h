#ifndef ERROR_H
#define ERROR_H

#include <stdio.h>

#define ERROR(msg) do { \
    fprintf(stderr, "[ERROR] %s:%d (%s) : %s\n", \
        __FILE__, __LINE__, __func__, msg); \
    exit(EXIT_FAILURE); \
} while (0)

#endif
