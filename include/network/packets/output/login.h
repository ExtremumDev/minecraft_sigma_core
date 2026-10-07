#ifndef LOGIN_PACKET_OUTPUT_H_SENTRY
#define LOGIN_PACKET_OUTPUT_H_SENTRY

#include "network/packets/output/base_packet.h"

namespace output_packets{
class CancelLoginPacket : public OutputPacket{
public:
    int Write();
    int GetPacketID() { return 0x00; }
};

class LoginSuccessPacket : public OutputPacket{
public:
    int Write();
    int GetPacketID() { return 0x02; }
};

}

#endif