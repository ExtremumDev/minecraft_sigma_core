
#ifndef INCOME_PACKET_H_SENTRY
#define INCOME_PACKET_H_SENTRY

#include "network/packets/base_packet.h"

namespace packets{

class HandshakePacket : public Packet{
    HandshakePacket(char *buffer);
public:
    static Packet *CreatePacket(char *buffer, int buffer_size);

};

};
#endif