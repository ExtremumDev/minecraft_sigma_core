#include "utils/string.h"
#include "utils/var_int.h"

char *parse_string(const char *buffer, int buffer_size, int *bytes_size)
{
    int char_number, length_size, src, dst;
    char *string;
    length_size = parse_var_int(&char_number, buffer, buffer_size);

    if(length_size <= 0){
        return 0;
    }

    *bytes_size = length_size;

    string = new char[char_number + 1];

    for(src = length_size, dst = 0; dst < char_number; src++, dst++){
        if(src >= buffer_size){
            delete[] string;
            return 0;
        }
        
        string[dst] = buffer[src];
        (*bytes_size)++;
    }
    string[dst] = 0;

    return string;
}