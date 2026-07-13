#ifndef CLIENT_SESSION_H_SENTRY
#define CLIENT_SESSION_H_SENTRY

#include <arpa/inet.h>

#include "network/packets/output/base_packet.h"

#include "network/handler.h"

class PacketManager;
class MinecraftServer;

enum fd_state {
    waiting_new_packet = 1,
    waiting_packet_length = 2,
    waiting_rest_of_packet = 3
};

enum game_session_state {
    handshaking_s = 1,
    login_s = 2,
    status_s = 3
};

class ClientSession : public FdHandler{
    sockaddr client_address;
    ssize_t client_addr_size;

    MinecraftServer *server;
    PacketManager *pm;
    
    fd_state current_state;
    char *buffer;
    ssize_t data_size, packet_length;

    game_session_state state;
    bool critical_error = false;

public:
    ClientSession(int socket_fd, sockaddr client_addr,
        ssize_t cl_addr_size, MinecraftServer *s, PacketManager *packm)
        : FdHandler(socket_fd), client_address(client_addr)
        , client_addr_size(cl_addr_size), server(s)
        , pm(packm), current_state(waiting_new_packet)
        , data_size(0), state(handshaking_s) {};

    void Handle(bool rd, bool wr);

    void CancelLogin();

    void SetState(game_session_state new_state) { state = new_state; }
    game_session_state GetState() { return state; }

    void CloseSession();
private:
    void SendPacket(OutputPacket *p);
    void TryReadPacketLength();
};

#endif