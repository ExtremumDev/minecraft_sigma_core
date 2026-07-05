#include "network/session/client_session.h"

#include <unistd.h>
#include <stdio.h>

#include "utils/var_int.h"


void ClientSession::Handle(bool rd, bool wr)
{
    int buf_size, res, fd = GetFd();
    if(rd){
        char buffer[1024];

        buf_size = read(fd, buffer, 1024);

        if(buf_size == -1){
            CloseSession();
        }
        else if(buf_size == 0){
            return;
        }

        int packet_id, packet_length;

        res = parse_var_int(&packet_length, buffer + res, buf_size - res);

        if(res == -1){
            write(2, "Invalid packet: invalid packet length\n", 29);
            CloseSession();
        }

        res = parse_var_int(&packet_id, buffer, buf_size);

        if(res == -1){
            write(2, "Invalid packet: invalid packet ID\n", 34);
            CloseSession();
        }

        Packet *new_packet = pm->CreatePacketObject(packet_id, packet_length - res, buffer);

        if(new_packet == 0){
            this->CloseSession();
        }

        new_packet->Process(this);
    }
}

void ClientSession::CloseSession()
{
    server->RemoveSession(this);
}