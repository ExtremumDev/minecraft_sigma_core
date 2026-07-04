#ifndef SERVER_H_SENTRY
#define SERVER_H_SENTRY

#include <arpa/inet.h>

#include "network/event_selector.h"
#include "network/handler.h"
#include "network/packets/packet_manager.h"

class MinecraftServer : public FdHandler{
private:
    EventSelector *ev_selector;
    PacketManager *packet_manager;
    
public:
    MinecraftServer(int fd, EventSelector *es) : FdHandler(fd), ev_selector(es) {};

    static MinecraftServer *CreateServer(const char *local_addr, short port, EventSelector *es);
    
    void Handle(bool rd, bool wr);
};

#endif