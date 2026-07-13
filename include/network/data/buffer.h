#ifndef BUFFER_H_SENTRY
#define BUFFER_H_SENTRY

#include <stdio.h>

class InputByteBuffer{
    const char *buffer;
    ssize_t buffer_size;
public:
    InputByteBuffer(const char *buf, ssize_t buf_size) : buffer(buf), buffer_size(buf_size) {};

    char *ReadString();
    int ReadVarInt(int &dst);
    int ReadInteger(char *dst, ssize_t int_type_size);
};

class OutputByteBuffer{
    char *buffer_start;
    char *buffer;
    ssize_t buffer_size, data_size;

public:
    OutputByteBuffer();

    const char *GetBuffer() { return buffer_start; }
    ssize_t GetDataSize() { return data_size; }
    void WriteInt(int value);
    void WriteVarInt(int value);
    void ExtendBuffer();
};

#endif