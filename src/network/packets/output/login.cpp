#include "network/packets/output/login.h"

int output_packets::CancelLoginPacket::Write()
{
    OutputByteBuffer *b = GetBuffer();
    OutputPacket::Write();
    b->WriteVarInt(0);
    return 0;
}