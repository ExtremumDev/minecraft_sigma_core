#include "network/packets/packet_manager.h"

#include "network/packets/input/base_packet.h"
#include "network/packets/input/login.h"

enum packet_types{
    handshake = 0x00,
};

InputPacket* PacketManager::CreatePacketObject(
    game_session_state session_state, int packet_id, InputByteBuffer *buffer)
{
    switch (packet_id)
    {
        case handshake:
            if(session_state == handshaking_s)
                return input_packets::HandshakePacket::CreatePacket(buffer);
            else if(session_state == login_s)
                return input_packets::StartLoginPacket::CreatePacket(buffer);
            break;
        
        default:
            return 0;
            break;
    }

    return 0;
}