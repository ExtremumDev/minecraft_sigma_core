#include "utils/var_int.h"

int parse_var_int(var_int *dst, const char *buffer, int buffer_size)
{
    dst->value = 0;
    dst->bytes_size = 0;

    do {
        int byte_value = *buffer & 0b01111111;

        dst->value |= byte_value << (7 * dst->bytes_size);

        dst->bytes_size++;
        buffer++;

        if(dst->bytes_size > 5){
            return -1;
        }
    } while(((*buffer & 0b10000000) != 0) && dst->bytes_size < buffer_size); /* If first bit of last
                                         byte == 0 => there are no more bytes farther */

    return 0;
}