
#ifndef PACKET_H_SENTRY
#define PACKET_H_SENTRY

class Packet{
    int packet_size;

public:
    Packet(int data_length, char *data_buffer);
};

#endif