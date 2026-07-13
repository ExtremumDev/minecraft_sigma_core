#ifndef PACKET_MANAGER_H_SENTRY
#define PACKET_MANAGER_H_SENTRY


#include "network/packets/input/base_packet.h"

class PacketManager{

public:
    InputPacket* CreatePacketObject(
        game_session_state session_state, int packet_id, InputByteBuffer *buffer);
};

#endif
