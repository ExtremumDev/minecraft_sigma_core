#include "utils/var_int.h"

#include <stdio.h>
#include <errno.h>

int parse_var_int(int *dst, const char *buffer, ssize_t buffer_size)
{
    int value = 0, bytes_size = 0;

    do {
        if(bytes_size >= buffer_size){
            errno = EAGAIN;
            return -1;
        }
        int byte_value = *buffer & 0b01111111;

        value |= byte_value << (7 * bytes_size);

        bytes_size++;
        buffer++;

        if(bytes_size > max_var_int_size){
            errno = EINVAL;
            return -1;
        }
    } while(((*buffer & 0b10000000) != 0)); /* If first bit of last
                                         byte == 0 => there are no more bytes farther */
    *dst = value;
    return bytes_size;
}

int write_var_int(int value, char *buffer)
{
    int i = 0;
    do{
        char byte = value & 0b01111111;
        value >>= 7;

        if(value != 0){
            byte |= 0b10000000;
        }

        buffer[i] = byte;
        i++; 
    } while(value != 0);
    return i;
}