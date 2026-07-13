
#ifndef PACKET_H_SENTRY
#define PACKET_H_SENTRY

#include "network/session/client_session.h"

class Packet{
    int packet_size;
    
public:

    virtual void Process(ClientSession *session) = 0;
};

#endif