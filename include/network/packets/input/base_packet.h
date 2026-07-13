#ifndef BASE_INPUT_PACKET_H_SENTRY
#define BASE_INPUT_PACKET_H_SENTRY

#include "network/session/client_session.h"

class InputPacket{
    int packet_size;
    
public:

    virtual void Process(ClientSession *session) = 0;

    virtual ~InputPacket();
};

#endif