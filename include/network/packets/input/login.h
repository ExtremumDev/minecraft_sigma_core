
#ifndef INCOME_PACKET_H_SENTRY
#define INCOME_PACKET_H_SENTRY

#include "network/packets/input/base_packet.h"

namespace input_packets{

class HandshakePacket : public InputPacket{
    int next_state;

    HandshakePacket(int protocol_version, char *hostname, unsigned short port, int next_state);
public:
    static InputPacket *CreatePacket(InputByteBuffer *buffer);

    void Process(ClientSession *s);

    ~HandshakePacket();
};

class StartLoginPacket : public InputPacket{
    StartLoginPacket(char *player_name);
public:
    static StartLoginPacket *CreatePacket(InputByteBuffer *buffer);

    void Process(ClientSession *s);
};

};
#endif