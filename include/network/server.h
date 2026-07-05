#ifndef SERVER_H_SENTRY
#define SERVER_H_SENTRY

#include <arpa/inet.h>

#include "network/event_selector.h"
#include "network/handler.h"
#include "network/packets/packet_manager.h"
#include "network/session/client_session.h"

class MinecraftServer : public FdHandler{
private:
    EventSelector *ev_selector;
    PacketManager *packet_manager;
    
public:
    MinecraftServer(int fd, EventSelector *es, PacketManager *pm)
        : FdHandler(fd)
        , ev_selector(es)
        , packet_manager(pm) {};

    static MinecraftServer *CreateServer(const char *local_addr, short port, EventSelector *es, PacketManager *pm);
    
    void RemoveSession(ClientSession *session);
    void Handle(bool rd, bool wr);
};

#endif