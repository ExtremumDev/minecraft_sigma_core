#include "network/packets/output/login.h"
#include <crypto++/md5.h>

int output_packets::CancelLoginPacket::Write()
{
    OutputByteBuffer *b = GetBuffer();
    OutputPacket::Write();
    b->WriteVarInt(0);
    return 0;
}

int output_packets::LoginSuccessPacket::Write()
{
    CryptoPP::MD5 m;
}