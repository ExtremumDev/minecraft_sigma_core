#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/select.h>

#include <unistd.h>

#include <stdio.h>

#include "network/server.h"
#include "network/session/client_session.h"

#define CONNECTION_QUEUE_SIZE 5

MinecraftServer *MinecraftServer::CreateServer(
    const char *server_addr, short port, EventSelector *es, PacketManager *pm)
{
    int ok, new_fd, opt = 1;
    sockaddr_in server_address;
    server_address.sin_port = htons(port);

    server_address.sin_family = AF_INET;
    ok = inet_aton(server_addr, &(server_address.sin_addr));

    if(ok == -1){
        return 0;
    }

    new_fd = socket(AF_INET, SOCK_STREAM, 0);

    setsockopt(new_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if(new_fd == -1){
        return 0;
    }

    ok = bind(new_fd, (sockaddr*) &server_address, sizeof(server_address));

    if(ok == -1){
        return 0;
    }

    ok = listen(new_fd, 5);

    if(ok == -1){
        return 0;
    }

    MinecraftServer *new_server = new MinecraftServer(new_fd, es, pm);

    return new_server;
}

void MinecraftServer::Handle(bool rd, bool wr)
{
    if(rd){
        sockaddr cl_addr;
        socklen_t cl_addr_size;
        int new_fd = accept(this->GetFd(), &cl_addr, &cl_addr_size);

        ClientSession *new_session = new ClientSession(new_fd, cl_addr, cl_addr_size, this, packet_manager);

        ev_selector->Add(new_session);
    }
}

void MinecraftServer::RemoveSession(ClientSession *s)
{

}