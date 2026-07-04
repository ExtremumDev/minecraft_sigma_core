
#ifndef VAR_INT_UTIL_H_SENTRY
#define VAR_INT_UTIL_H_SENTRY

struct var_int{
    int value;
    char bytes_size;
};

int parse_var_int(var_int *dst, const char *buffer, int buffer_size);
#endif