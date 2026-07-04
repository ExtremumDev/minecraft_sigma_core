#include "network/packets/packet_manager.h"

enum packet_types{
    handshake = 0x00,
};

Packet* PacketManager::CreatePacketObject(int packet_id)
{
    Packet *packet;
    switch (packet_id)
    {
        case handshake:
            packet = new 
            break;
        
        default:
            return 0;
            break;
    }
}