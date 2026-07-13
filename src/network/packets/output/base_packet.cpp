#include "network/packets/output/base_packet.h"

int OutputPacket::Write()
{
    WritePacketID();
    return 0;
}

void OutputPacket::WritePacketID()
{
    buffer->WriteVarInt(GetPacketID());
}


OutputPacket::~OutputPacket()
{

}