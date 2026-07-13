#include "network/packets/utils/read_packet.h"

#include "utils/string.h"

int utils::read_next_var_int(int &var, InputByteBuffer *buffer)
{
    int res;

    res = buffer->ReadVarInt(var);

    if(res == -1){
        write(2, "Invalid host name in handshake packet\n", 38);
        return -1;
    }

    return 0;
}

int utils::read_next_string(char *&string, InputByteBuffer *buffer)
{
    string = buffer->ReadString();

    if(string == 0){
        write(2, "Invalid hostname in handshake packet\n", 37);
        return -1;
    }

    return 0;
}

int utils::read_next_integer(char *dst, ssize_t int_size, InputByteBuffer *buffer)
{
    int res;

    res = buffer->ReadInteger(dst, int_size);

    if(res == -1){
        write(2, "Invalid integer in\n", 19);
        return -1;
    }

    return 0;
}