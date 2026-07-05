#include "network/packets/packet_manager.h"

#include "network/packets/income.h"

enum packet_types{
    handshake = 0x00,
};

Packet* PacketManager::CreatePacketObject(int packet_id, int data_length, char *data)
{
    Packet *packet;
    switch (packet_id)
    {
        case handshake:
            return packets::HandshakePacket::CreatePacket(data, data_length);
            break;
        
        default:
            return 0;
            break;
    }
}