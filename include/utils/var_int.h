
#ifndef VAR_INT_UTIL_H_SENTRY
#define VAR_INT_UTIL_H_SENTRY

#include <stdio.h>

enum {
    max_var_int_size = 5
};

int parse_var_int(int *dst, const char *buffer, ssize_t buffer_size);

int write_var_int(int value, char *buff);
#endif