#include "network/data/buffer.h"

#include <string.h>

#include "utils/var_int.h"

enum {
    base_buffer_size = 1024,
    base_buffer_increase = 512,
};

OutputByteBuffer::OutputByteBuffer()
    : data_size(0)
{
    this->buffer_start = new char[base_buffer_size];
    this->buffer = buffer_start;
    this->buffer_size = base_buffer_size;
}

void OutputByteBuffer::ExtendBuffer()
{
    char *new_buffer = new char[this->buffer_size + base_buffer_increase];

    memcpy(new_buffer, this->buffer_start, this->buffer_size);

    delete[] this->buffer_start;

    this->buffer_start = new_buffer;
}

void OutputByteBuffer::WriteVarInt(int value)
{
    do{
        char byte = value & 0b01111111;
        value >>= 7;

        if(value != 0){
            byte |= 0b10000000;
        }
        if(data_size >= buffer_size){
            ExtendBuffer();
        }
        *buffer = byte;
        buffer++;
        data_size++;
    } while(value != 0);
}

int InputByteBuffer::ReadVarInt(int &dst)
{
    int res;
    res = parse_var_int(&dst, buffer, buffer_size);

    if(res == -1)
        return -1;
    
    buffer += res;
    buffer_size -= res;
    return 0;
}

char *InputByteBuffer::ReadString()
{
    int res, char_number, dst;
    char *string;

    res = ReadVarInt(char_number);

    if(res == -1){
        return 0;
    }

    string = new char[char_number + 1];

    for(dst = 0; dst < char_number; dst++){
        if(buffer_size <= 0){
            delete[] string;
            return 0;
        }
        
        string[dst] = *buffer;
        buffer++;
        buffer_size--;
    }
    string[dst] = 0;

    return string;
}
int InputByteBuffer::ReadInteger(char *dst, ssize_t int_type_size)
{
    int i;
    for(i = 0; i < int_type_size; i++){
        if(i >= buffer_size){
            return -1;
        }

        dst[int_type_size - i - 1] = buffer[i];
    }

    buffer += i;
    buffer_size -= i;

    return 0;
}