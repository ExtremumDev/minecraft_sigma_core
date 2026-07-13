#ifndef READ_PACKET_UTIL_H_SENTRY
#define READ_PACKET_UTIL_H_SENTRY

#include <unistd.h>
#include <stdio.h>

#include "network/data/buffer.h"
#include "utils/var_int.h"

namespace utils{

int read_next_var_int(int &var, InputByteBuffer *buffer);

int read_next_string(char *&string, InputByteBuffer *buffer);

int read_next_integer(char *dst, ssize_t int_size, InputByteBuffer *buffer);
}
#endif