#ifndef CLIENT_SESSION_H_SENTRY
#define CLIENT_SESSION_H_SENTRY

#include <arpa/inet.h>

#include "network/handler.h"
#include "server.h"

class ClientSession : public FdHandler{
    sockaddr client_address;
    ssize_t client_addr_size;

    MinecraftServer *server;
    PacketManager *pm;

    void CloseSession();
public:
    ClientSession(int socket_fd, sockaddr client_addr,
        ssize_t cl_addr_size, MinecraftServer *s, PacketManager *packm)
        : FdHandler(socket_fd), client_address(client_addr)
        , client_addr_size(cl_addr_size), server(s)
        , pm(packm) {};

    void Handle(bool rd, bool wr);
};

#endif