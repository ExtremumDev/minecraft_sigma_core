#ifndef PACKET_MANAGER_H_SENTRY
#define PACKET_MANAGER_H_SENTRY


#include "network/packets/base_packet.h"

class PacketManager{

public:
    Packet* CreatePacketObject(int packet_id, int data_length, char *data);
};

#endif
